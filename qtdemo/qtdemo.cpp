/*
        QTDEMO.cpp  -  SQSL qt demo application

        The Structured Query Scripting Language
        Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

        Initial release: Aug 2021
        Current release: Dec 2026

        This library is free software; you can redistribute it and/or
        modify it under the terms of the GNU Lesser General Public
        License as published by the Free Software Foundation; either
        version 2.1 of the License, or (at your option) any later version.

        This library is distributed in the hope that it will be useful,
        but WITHOUT ANY WARRANTY; without even the implied warranty of
        MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
        Lesser General Public License for more details.

        You should have received a copy of the GNU Lesser General Public
        License along with this library; if not, write to the Free Software
        Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
*/

#include <errno.h>
#include <functional>
#include <signal.h>
#include <string.h>
extern "C" {
#include <cascc.h>
#include <cexpc.h>
#include <crqxp.h>
#include <csqrc.h>
#include <csqpc.h>
#include <ctypc.h>
}
#include "qtdemo.h"
#include "ui_qtdemo.h"
#include <QApplication>
#include <QAbstractTextDocumentLayout>
#include <QActionGroup>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFontDatabase>
#include <QHeaderView>
#include <QInputDialog>
#include <QKeyEvent>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSaveFile>
#include <QScrollBar>
#include <QStyle>
#include <QStyleFactory>
#include <QTreeWidget>
#include <QVariant>
#include <QVector>
#include <QVBoxLayout>

#ifdef NT
#include <QDir>
#include <QStandardPaths>
#endif

// TODO preferences
#define COLOUR_BKG Qt::white
#define COLOUR_HILITE (QColor(Qt::lightGray).lighter(120))
#define COLOUR_LINES Qt::darkGray
#define COLOUR_FONT Qt::black

constexpr const char *DEFAULT_HTML_HEADER = R"(<!DOCTYPE HTML>
<HTML>
<HEAD>
<META CHARSET="utf-8">
<META NAME="generator" CONTENT="generated with sqsl">
<STYLE>
body {
    margin: 16px;
    background-color: #ffffff;
    color: #243041;
    font-family: sans-serif;
    font-size: 10pt;
}
table {
    margin: 8px 0 12px;
    border: 1px solid #b4c0cc;
    border-collapse: collapse;
}
th, td {
    padding: 5px 9px;
    border: 1px solid #d8e0e8;
    white-space: nowrap;
}
th {
    background-color: #eaf0f6;
    color: #243b53;
}
pre {
    margin: 6px 0;
    font-family: monospace;
    font-size: 10pt;
    white-space: pre;
}
</STYLE>
</HEAD>
<BODY>
)";


constexpr const char *DEFAULT_HTML_FOOTER = "\n</BODY>\n</HTML>\n";

#define SQSL_FLAGS K_verbose|K_dml|K_noconf|K_preserve
#define ERRMSGSZ 256

// Not going to have a header file for one forward declaration
extern "C" char *parse_args(int argc, char **argv, fgw_loc_t *vars, int *width, int *is_html);

template <typename Result>
static QAction *addMenuAction(QMenu *menu, const QString &text, const QKeySequence &shortcut,
                              mainWindow *window, Result (mainWindow::*slot)()) {
    QAction *action = menu->addAction(text);
    action->setShortcut(shortcut);
    QObject::connect(action, &QAction::triggered, window, slot);
    return action;
}

int main(int argc, char *argv[]) {
    fgw_loc_t vars;

    QApplication app(argc, argv);
    char *inFile = parse_args(argc, argv, &vars, NULL, NULL);
    mainWindow *window = new mainWindow(&vars, inFile);
    window->show();

    // we ignore SIGINT when not execute it and send it to the runner when we are
    signal(SIGINT, SIG_IGN);
    return app.exec();
}

mainWindow::mainWindow(fgw_loc_t *vars, char *inFile, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::mainWindow),
#ifdef NT
      settings(QDir(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation))
                   .filePath(QStringLiteral(COMP_NAME COMP_NAME ".ini")), QSettings::IniFormat) {
#else
      settings(QSettings::NativeFormat, QSettings::UserScope, QStringLiteral(COMP_NAME)) {
#endif

    // set up runner environment
    env.vars = vars;
    memset(&env.txtvar, 0, sizeof(env.txtvar));
    env.txtvar.loc_loctype=LOCMEMORY;
    env.txtvar.loc_indicator=-1;
    runningTab = NULL;

    const QString savedTheme = settings.value("theme").toString();
    if (!savedTheme.isEmpty())
        QApplication::setStyle(savedTheme);

    // set up UI elements
    ui->setupUi(this);

    htmlWrapper.header = settings.value("html/header", QString::fromUtf8(DEFAULT_HTML_HEADER)).toString();
    htmlWrapper.footer = settings.value("html/footer", QString::fromUtf8(DEFAULT_HTML_FOOTER)).toString();
    const bool htmlEnabled = settings.value("html/enabled", false).toBool();

    setAcceptDrops(true);
    setWindowIcon(QIcon(":/icons/sqsl.png"));
    setWindowTitle("SQSL QT demo");

    untitledCount = 0;

    // set up tab widget
    tabs = new QTabWidget(this);
    tabs->setMovable(true);
    tabs->setTabsClosable(true);
    tabs->setUsesScrollButtons(true);
    tabs->tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(tabs->tabBar(), &QTabBar::customContextMenuRequested,
            this, &mainWindow::showTabContextMenu);

    // TODO would be nice to have it floating
    QToolButton *newTabButton = new QToolButton;
    newTabButton->setText("+");
    newTabButton->setToolTip("New File");
    newTabButton->setAutoRaise(true);
    connect(newTabButton, SIGNAL(clicked()), this, SLOT(createFile()));
    tabs->setCornerWidget(newTabButton, Qt::TopRightCorner);

    createFile();
    if (inFile != NULL)
	openFile(QString(inFile));

    // set up menu bar
    QMenu *fileMenu = new QMenu("File");
    QMenu *editMenu = new QMenu("Edit");

    addMenuAction(fileMenu, "New File", QKeySequence(KEY_MODIFIER | Qt::Key_N), this, &mainWindow::createFile);
    addMenuAction(fileMenu, "Open File", QKeySequence(KEY_MODIFIER | Qt::Key_O), this, &mainWindow::openFile);
    fileMenu->addSeparator();
    addMenuAction(fileMenu, "Save File", QKeySequence(KEY_MODIFIER | Qt::Key_S), this, &mainWindow::saveFile);
    addMenuAction(fileMenu, "Save As...", QKeySequence(KEY_MODIFIER | Qt::SHIFT | Qt::Key_S), this, &mainWindow::saveFileAs);
    fileMenu->addSeparator();
    fileMenu->addAction("Close File", this, SLOT(closeFile()));
    fileMenu->addSeparator();
    runMenuAction = addMenuAction(fileMenu, "Run", QKeySequence(KEY_MODIFIER | Qt::Key_R), this, &mainWindow::execute);
    stopMenuAction = addMenuAction(fileMenu, "Stop", QKeySequence(KEY_MODIFIER | Qt::Key_Delete), this, &mainWindow::cancel);
    fileMenu->addSeparator();
    addMenuAction(fileMenu, "Exit", QKeySequence(KEY_MODIFIER | Qt::Key_Q), this, &mainWindow::closeWindow);

    addMenuAction(editMenu, "Cut", Qt::CTRL | Qt::Key_X, this, &mainWindow::slotCut);
    addMenuAction(editMenu, "Copy", Qt::CTRL | Qt::Key_C, this, &mainWindow::slotCopy);
    addMenuAction(editMenu, "Paste", Qt::CTRL | Qt::Key_V, this, &mainWindow::slotPaste);
    addMenuAction(editMenu, "Undo", Qt::CTRL | Qt::Key_U, this, &mainWindow::slotUndo);
    addMenuAction(editMenu, "Select All", Qt::CTRL | Qt::Key_A, this, &mainWindow::slotSelectAll);
    editMenu->addSeparator();
    htmlAction = editMenu->addAction("HTML");
    htmlAction->setCheckable(true);
    htmlAction->setChecked(htmlEnabled);
    htmlAction->setToolTip("Start scripts in HTML output mode");

    QMenu *widthMenu = editMenu->addMenu("Width");
    QActionGroup *widthActions = new QActionGroup(widthMenu);
    bool validWidth;
    int savedWidth = settings.value("output/width", WIDTH_DEFAULT).toInt(&validWidth);
    if (!validWidth)
        savedWidth = WIDTH_DEFAULT;
    const int widths[] = {WIDTH_DEFAULT, 132, WIDTH_NOWRAP};
    for (int option : widths) {
        QAction *action = widthMenu->addAction(option == WIDTH_NOWRAP
            ? QStringLiteral("NOWRAP") : QString::number(option));
        action->setData(option);
        action->setCheckable(true);
        widthActions->addAction(action);
        const int tableWidth = option == WIDTH_NOWRAP ? WIDTH_TABULAR_ZERO : -option;
        if (option == WIDTH_DEFAULT || savedWidth == option || savedWidth == tableWidth) {
            nonTableWidthAction = action;
            width = htmlEnabled && savedWidth == tableWidth ? tableWidth : option;
        }
    }
    QAction *tableWidthAction = widthMenu->addAction("TABLE");
    tableWidthAction->setCheckable(true);
    widthActions->addAction(tableWidthAction);
    tableWidthAction->setEnabled(htmlEnabled);
    QAction *selectedWidthAction = width < 0 ? tableWidthAction : nonTableWidthAction;
    selectedWidthAction->setChecked(true);

    addMenuAction(editMenu, "HTML Wrapper", QKeySequence(KEY_MODIFIER | Qt::Key_W), this, &mainWindow::editHtmlWrapper);

    QMenu *themeMenu = editMenu->addMenu("Theme");
    QActionGroup *themeActions = new QActionGroup(themeMenu);
    const QString currentTheme = QApplication::style()->objectName();
    for (const QString &theme : QStyleFactory::keys()) {
        QAction *action = themeMenu->addAction(theme);
        themeActions->addAction(action);
        action->setCheckable(true);
        action->setChecked(theme.compare(currentTheme, Qt::CaseInsensitive) == 0);
    }
    connect(themeActions, &QActionGroup::triggered, this, [this](QAction *action) {
        tabs->setTabsClosable(false);
        QApplication::setStyle(action->text());
        tabs->setTabsClosable(true);
        if (runningTab)
            setRunning(runningTab);
    });
    connect(qApp, &QApplication::aboutToQuit, this, [this] {
        settings.setValue("theme", QApplication::style()->objectName());
        syncSettings();
    });

    ui->menuBar->addMenu(fileMenu);
    ui->menuBar->addMenu(editMenu);
    ui->menuBar->setVisible(true);

    // set up tool bar
    ui->mainToolBar->addAction(QIcon(":/icons/new.png"), "New File", this, SLOT(createFile()));
    ui->mainToolBar->addAction(QIcon(":/icons/open.png"), "Open File", this, SLOT(openFile()));
    ui->mainToolBar->addAction(QIcon(":/icons/save.png"), "Save File", this, SLOT(saveFile()));
    ui->mainToolBar->addAction(QIcon(":/icons/save_as.png"), "Save File As", this, SLOT(saveFileAs()));
    ui->mainToolBar->addSeparator();
    runBarAction = ui->mainToolBar->addAction(QIcon(":/icons/run.png"), "Run", this, SLOT(execute()));
    stopBarAction = ui->mainToolBar->addAction(QIcon(":/icons/stop.png"), "Stop", this, SLOT(cancel()));
    QAction *htmlBarAction = ui->mainToolBar->addAction(QIcon(":/icons/html.png"), htmlAction->text());
    htmlBarAction->setToolTip(htmlAction->toolTip());
    htmlBarAction->setCheckable(true);
    htmlBarAction->setChecked(htmlEnabled);
    connect(htmlBarAction, &QAction::toggled, htmlAction, &QAction::setChecked);
    connect(htmlAction, &QAction::toggled, htmlBarAction, &QAction::setChecked);
    connect(htmlAction, &QAction::toggled, this, [this, tableWidthAction](bool enabled) {
        if (!enabled && tableWidthAction->isChecked())
            nonTableWidthAction->trigger();
        tableWidthAction->setEnabled(enabled);
        settings.setValue("html/enabled", enabled);
        syncSettings();
    });
    QToolButton *widthButton = new QToolButton;
    widthButton->setText(selectedWidthAction->text());
    widthButton->setToolTip("Output width");
    widthButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
    widthButton->setMenu(widthMenu);
    widthButton->setPopupMode(QToolButton::InstantPopup);
    ui->mainToolBar->addWidget(widthButton);
    connect(widthActions, &QActionGroup::triggered, this, [this, tableWidthAction, widthButton](QAction *action) {
        if (action != tableWidthAction) {
            nonTableWidthAction = action;
            width = action->data().toInt();
        } else if (width >= 0) {
            width = width == WIDTH_NOWRAP ? WIDTH_TABULAR_ZERO : -width;
        }
        widthButton->setText(action->text());
        settings.setValue("output/width", width);
        syncSettings();
    });
    ui->mainToolBar->addSeparator();
    ui->mainToolBar->addAction(QIcon(":/icons/copy.png"), "Copy", this, SLOT(slotCopy()));
    ui->mainToolBar->addAction(QIcon(":/icons/cut.png"), "Cut", this, SLOT(slotCut()));
    ui->mainToolBar->addAction(QIcon(":/icons/paste.png"), "Paste", this, SLOT(slotPaste()));
    ui->mainToolBar->addAction(QIcon(":/icons/undo.png"), "Undo", this, SLOT(slotUndo()));

    setCentralWidget(tabs);
    tabs->currentWidget()->setFocus();
    connect(tabs, SIGNAL(tabCloseRequested(int)), this, SLOT(closeTab(int)));
    connect(tabs, SIGNAL(currentChanged(int)), this, SLOT(switchTab(int)));
    setRunning(nullptr);
}

mainWindow::~mainWindow() {
    fgw_sqlrelease(env.vars);
    delete ui;
}

int mainWindow::addTab(codeEditor *editor, const QString &title) {
    connect(editor->document(), &QTextDocument::modificationChanged, this, &mainWindow::setTabToolTip);
    return tabs->addTab(editor, title);
}

codeEditor *mainWindow::editorAt(int index) const {
    return static_cast<codeEditor *>(tabs->widget(index));
}

// file menu and tab management slots

void mainWindow::createFile() {
    QString title = "untitled";
    if (untitledCount++ != 0)
        title += " " + QString::number(untitledCount);
    tabs->setCurrentIndex(addTab(new codeEditor(codeEditor::Script), title));
    setTabToolTip();
}

void mainWindow::openFile() {
    QString filepath = QFileDialog::getOpenFileName(this, "Choose file", "");
    if (filepath.isEmpty())
        return;
    openFile(filepath);
}

void mainWindow::openFile(const QString& filepath) {
    QFile file(filepath);
    if (!file.open(QIODevice::ReadOnly)) {
        (new QErrorMessage(this))->showMessage("Cannot open file!");
        return;
    }

    codeEditor *current = editorAt(tabs->currentIndex());
    if (current && current->isScript() && !current->isReadOnly() &&
        current->filePath.isEmpty() && current->document()->isEmpty())
        delete current;

    codeEditor *editor = new codeEditor(codeEditor::Script);
    editor->filePath = filepath;
    editor->setPlainText(QString::fromUtf8(file.readAll()));
    tabs->setCurrentIndex(addTab(editor, QFileInfo(filepath).fileName()));
    setTabToolTip();
}

bool mainWindow::saveFile() {
    codeEditor *editor = editorAt(tabs->currentIndex());
    return editor->filePath.isEmpty() ? saveFileAs() : saveToFile(editor->filePath);
}

bool mainWindow::saveFileAs() {
    codeEditor *editor = editorAt(tabs->currentIndex());
    QString title = tabs->tabText(tabs->currentIndex());
    QString filename = editor->filePath.isEmpty() ? title : editor->filePath;
    QString filepath = QFileDialog::getSaveFileName(this, "Save " + title, filename);

    if (filepath.isEmpty())
        return false;
    if (QFileInfo(filepath).suffix().isEmpty()) {
        if (editor->isScript())
            filepath.append(".sqsl");
        else
            filepath.append(editor->isHtml() ? ".html" : ".txt");
    }
    return saveToFile(filepath);
}

bool mainWindow::saveToFile(const QString &filepath) {
    codeEditor *editor = editorAt(tabs->currentIndex());
    QSaveFile file(filepath);
    QByteArray content = (editor->isHtml() ? editor->htmlSource() : editor->toPlainText()).toUtf8();
    if (!file.open(QIODevice::WriteOnly) || file.write(content) != content.size() || !file.commit()) {
        (new QErrorMessage(this))->showMessage("Cannot save file!");
        return false;
    }

    editor->filePath = filepath;
    tabs->setTabText(tabs->currentIndex(), QFileInfo(filepath).fileName());
    editor->document()->setModified(false);
    setTabToolTip();
    return true;
}

bool mainWindow::saveAllFiles() {
    int current_index = tabs->currentIndex();
    bool saved = true;
    for (int i = 0; i < tabs->count(); ++i) {
        if (editorAt(i)->document()->isModified()) {
            tabs->setCurrentIndex(i);
            if (!saveFile()) {
                saved = false;
                break;
            }
        }
    }
    tabs->setCurrentIndex(current_index);
    return saved;
}

void mainWindow::closeTab(int idx) {
    codeEditor *editor = editorAt(idx);
    if (!editor || editor == runningTab || (runningTab && editor == runningTab->results))
        return;

    if (editor->document()->isModified()) {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Saving changes", "Save changes before closing?",
                                      QMessageBox::Yes|QMessageBox::No);
        if (reply == QMessageBox::Yes) {
            tabs->setCurrentIndex(idx);
            if (!saveFile())
                return;
        }
    }
    delete editor;

    if (tabs->count() == 0)
        createFile();
    tabs->currentWidget()->setFocus();
}

void mainWindow::switchTab(int idx) {
    codeEditor *editor = editorAt(idx);
    if (editor) {
        bool runEnabled = !runningTab && editor->isScript();
        runMenuAction->setEnabled(runEnabled);
        runBarAction->setEnabled(runEnabled);
        setTabToolTip();
    }
}

void mainWindow::showTabContextMenu(const QPoint &position) {
    QTabBar *tabBar = tabs->tabBar();
    int index = tabBar->tabAt(position);
    const codeEditor *editor = editorAt(index);
    if (!editor || !editor->isHtml())
        return;

    QString html = editor->htmlSource();
    QString title = tabs->tabText(index) + " - HTML Source";
    QMenu menu;
    QAction *showSource = menu.addAction("Show Source");
    if (menu.exec(tabBar->mapToGlobal(position)) != showSource)
        return;

    QDialog *dialog = new QDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setWindowTitle(title);

    QPlainTextEdit *source = new QPlainTextEdit(html, dialog);
    source->setReadOnly(true);
    source->setLineWrapMode(QPlainTextEdit::NoWrap);
    source->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Close, dialog);
    connect(buttons, &QDialogButtonBox::rejected, dialog, &QDialog::reject);

    QVBoxLayout *layout = new QVBoxLayout(dialog);
    layout->addWidget(source);
    layout->addWidget(buttons);
    dialog->resize(720, 480);
    dialog->show();
}

void mainWindow::closeFile() {
    closeTab(tabs->currentIndex());
}

bool mainWindow::closeAllFiles() {
    if (runningTab)
        return false;

    for (int i = 0; i < tabs->count(); ++i) {
        if (!editorAt(i)->document()->isModified())
            continue;
        auto reply = QMessageBox::question(
            this, "Save all changes", "Save all changes before closing?",
            QMessageBox::Yes|QMessageBox::No);
        if (reply == QMessageBox::Yes && !saveAllFiles())
            return false;
        break;
    }
    while (tabs->count() > 0)
        delete tabs->widget(0);

    return true;
}

void mainWindow::closeWindow() {
    if (closeAllFiles())
	QApplication::quit();
}

void mainWindow::closeEvent(QCloseEvent *event) {
    event->setAccepted(closeAllFiles());
}

// sqsl execution slots

void mainWindow::execute() {
    codeEditor *editor = editorAt(tabs->currentIndex());
    if (!editor || !editor->isScript() || runningTab)
        return;

#ifndef NT
    hasRunnerThreadId = false;
#endif
    setRunning(editor);
    if (!editor->results) {
        editor->results = new codeEditor(codeEditor::Results);
        addTab(editor->results, "results for " + tabs->tabText(tabs->currentIndex()));
    }
    tabs->setCurrentWidget(editor->results);

    int flags = SQSL_FLAGS | K_width | (htmlAction->isChecked() ? K_html : K_plain);
    executionThread = new runner(&env, editor->toPlainText().toUtf8(), flags, width, this);
    connect(executionThread, &QThread::finished, this, &mainWindow::completeExecution);
    connect(executionThread, &runner::showStatus, this, [this](const QString &message) {
        ui->statusBar->showMessage(message);
    });
#ifndef NT
    connect(executionThread, &runner::runnerId, this, [this](void *id) {
        runnerThreadId = reinterpret_cast<pthread_t>(id);
        hasRunnerThreadId = true;
    });
#endif
    ui->statusBar->clearMessage();
    executionThread->start();
}

void mainWindow::completeExecution() {
    QString output = QString::fromLocal8Bit(env.txtvar.loc_buffer, env.txtvar.loc_size);
    runningTab->results->setOutput(output, executionThread->outputIsHtml(), htmlWrapper);
    fgw_freetext(&env.txtvar);
#ifndef NT
    hasRunnerThreadId = false;
#endif
    setRunning(nullptr);
    executionThread->deleteLater();
    switchTab(tabs->currentIndex());
}

void mainWindow::cancel() {
#ifdef NT
    rqx_sendbreak();
#else
    if (hasRunnerThreadId)
        pthread_kill(runnerThreadId, SIGINT);
#endif
}

void mainWindow::setRunning(codeEditor *editor) {
    const bool running = editor != nullptr;
    if (codeEditor *script = running ? editor : runningTab) {
        const int index = tabs->indexOf(script);
        QTabBar *tabBar = tabs->tabBar();
        const auto closeSide = static_cast<QTabBar::ButtonPosition>(
            tabBar->style()->styleHint(QStyle::SH_TabBar_CloseButtonPosition, nullptr, tabBar));
        if (QWidget *button = tabBar->tabButton(index, closeSide))
            button->setEnabled(!running);
        script->setReadOnly(running);
    }
    runningTab = editor;
    runMenuAction->setVisible(!running);
    runBarAction->setVisible(!running);
    stopMenuAction->setVisible(running);
    stopBarAction->setVisible(running);
}

void mainWindow::syncSettings() {
    settings.sync();
    if (settings.status() != QSettings::NoError)
        ui->statusBar->showMessage("Cannot save settings to " + settings.fileName());
}

// edit menu slots

void mainWindow::editHtmlWrapper() {
    if (htmlWrapperEditor) {
        htmlWrapperEditor->raise();
        htmlWrapperEditor->activateWindow();
        return;
    }

    QDialog *dialog = new QDialog(this);
    htmlWrapperEditor = dialog;
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setWindowTitle("HTML Wrapper");

    QFont font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    QPlainTextEdit *header = new QPlainTextEdit(htmlWrapper.header, dialog);
    header->setFont(font);
    QPlainTextEdit *footer = new QPlainTextEdit(htmlWrapper.footer, dialog);
    footer->setFont(font);
    QLabel *headerLabel = new QLabel("&Header (before results)", dialog);
    headerLabel->setBuddy(header);
    QLabel *footerLabel = new QLabel("&Footer (after results)", dialog);
    footerLabel->setBuddy(footer);

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Apply | QDialogButtonBox::Cancel, dialog);
    auto apply = [this, header, footer] {
        htmlWrapper = {header->toPlainText(), footer->toPlainText()};
        settings.setValue("html/header", htmlWrapper.header);
        settings.setValue("html/footer", htmlWrapper.footer);
        syncSettings();
        for (int index = 0; index < tabs->count(); ++index)
            editorAt(index)->applyHtmlWrapper(htmlWrapper);
    };
    connect(buttons->button(QDialogButtonBox::Apply), &QPushButton::clicked, dialog, apply);
    connect(buttons, &QDialogButtonBox::accepted, dialog, [dialog, apply] {
        apply();
        dialog->accept();
    });
    connect(buttons, &QDialogButtonBox::rejected, dialog, &QDialog::reject);

    QVBoxLayout *layout = new QVBoxLayout(dialog);
    layout->addWidget(headerLabel);
    layout->addWidget(header, 3);
    layout->addWidget(footerLabel);
    layout->addWidget(footer, 1);
    layout->addWidget(buttons);
    dialog->resize(720, 500);
    dialog->show();
}

void mainWindow::slotCopy() {
    editorAt(tabs->currentIndex())->copy();
}

void mainWindow::slotCut() {
    editorAt(tabs->currentIndex())->cut();
}

void mainWindow::slotSelectAll() {
    editorAt(tabs->currentIndex())->selectAll();
}

void mainWindow::slotPaste() {
    editorAt(tabs->currentIndex())->paste();
}

void mainWindow::slotUndo() {
    editorAt(tabs->currentIndex())->undo();
}

// editor tab state change

void mainWindow::setTabToolTip() {
    int index = tabs->currentIndex();
    codeEditor *editor = editorAt(index);
    if (!editor)
        return;

    QString tip = tabs->tabText(index);
    tip.append(editor->document()->isModified() ? " - changed" : " - not changed");
    tabs->setTabToolTip(index, tip);
}

// SQSL runner

runner::runner(runnerenv_t *env, const QByteArray &query, int flags, int width, QWidget *parent)
    : env(env), query(query), flags(flags), width(width) {
    memset(&execinfo, 0, sizeof(execinfo));
    execinfo.context = parent;
}

bool runner::outputIsHtml() const {
    return execinfo.html != 0;
}

void runner::run() {
#ifndef NT
    emit runnerId((void *) pthread_self());
#endif
    int r = fgw_sqlexec(query.data(), query.size(), 0, flags, width,
                        env->vars, &env->txtvar, &execinfo);
    if (r != 0) {
        char errmsg[ERRMSGSZ];

        fgw_errmsg(r, &execinfo.errorinfo, (char *) errmsg, sizeof(errmsg));
        emit showStatus(errmsg);
    }
}

// SQSL interface

namespace {

struct PickListItem {
    QString code;
    QString desc;
};

static QWidget *dialogParent(execinfo_t *execinfo) {
    return execinfo ? static_cast<QWidget *>(execinfo->context) : nullptr;
}

static void runOnUiThread(QWidget *window, const std::function<void()> &fn) {
    if (QThread::currentThread() == window->thread())
        fn();
    else
        QMetaObject::invokeMethod(window, fn, Qt::BlockingQueuedConnection);
}

static int copyToExpBuf(const QString &value, char *e_buf, int *len) {
    if (!e_buf || !len || *len <= 0)
        return RC_NOMEM;
    QByteArray bytes = value.toUtf8();
    if (bytes.size() >= *len)
        return RC_NOMEM;
    memcpy(e_buf, bytes.constData(), static_cast<size_t>(bytes.size()));
    e_buf[bytes.size()] = '\0';
    *len -= bytes.size();
    return 0;
}

static QString formatPickSelection(const QVector<PickListItem> &selected, bool coded,
                                   const QString &sep, const QString &qOpen, const QString &qClose) {
    QStringList parts;
    parts.reserve(selected.size());
    for (const PickListItem &item : selected)
        parts.append(qOpen + (coded ? item.code : item.desc) + qClose);
    return parts.join(sep);
}

static int loadStreamItems(fgw_fdesc *sd, bool coded, QVector<PickListItem> &items) {
    sd->fd_linelen = 0;
    QByteArray content;
    int r;
    while ((r = fgw_fdread(sd)) > 0) {
        content.append(sd->fd_buf, r);
        sd->fd_buflen = 0;
    }
    if (r < 0)
        return errno;
    const QList<QByteArray> lines = content.split('\n');
    for (const QByteArray &rawLine : lines) {
        const int hashIdx = rawLine.indexOf('#');
        const QString line = QString::fromLocal8Bit(hashIdx >= 0 ? rawLine.left(hashIdx) : rawLine).trimmed();
        if (line.isEmpty())
            continue;
        if (coded) {
            int split = -1;
            for (int i = 0; i < line.size(); ++i) {
                if (line.at(i).isSpace()) {
                    split = i;
                    break;
                }
            }
            if (split < 0)
                continue;
            const QString code = line.left(split);
            const QString desc = line.mid(split).trimmed();
            if (!code.isEmpty() && !desc.isEmpty())
                items.append({code, desc});
        } else {
            items.append({QString(), line});
        }
    }
    return 0;
}

static int loadPickListItems(int tok, const char *txt, bool coded, QVector<PickListItem> &items) {
    if (!txt)
        return RC_NDATA;
    int rc = 0;
    switch (tok) {
      case TOK_READ: {
        QByteArray copy(txt);
        char *filename = copy.data();
        while (*filename) {
            while (*filename && strchr(" \t\n\r", *filename))
                filename++;
            if (!*filename)
                break;
            char *space = strpbrk(filename, " \t\n\r");
            if (space)
                *space = '\0';
            fgw_fdesc *sd = fgw_fileopen(filename, const_cast<char *>("r"));
            if (!sd) {
                rc = errno;
                break;
            }
            rc = loadStreamItems(sd, coded, items);
            fgw_fdclose(sd);
            if (rc || !space)
                break;
            filename = space + 1;
        }
        break;
      }
      case TOK_EXEC: {
        QByteArray cmd(txt);
        fgw_fdesc *sd = fgw_pipeopen(cmd.data(), const_cast<char *>("r"));
        if (!sd)
            return errno;
        rc = loadStreamItems(sd, coded, items);
        fgw_fdclose(sd);
        break;
      }
      case TOK_SELECT: {
        fgw_stmttype *stmt = rqx_newstatement(nullptr);
        if (!stmt)
            return RC_NOMEM;
        rqx_setstmtcon(stmt, rqx_getconnection(), nullptr, nullptr);
        QByteArray query(txt);
        rqx_prepare(stmt, query.data());
        rc = stmt->ca->sqlcode;
        if (!rc) {
            if (stmt->curstate == ST_EXECUTABLE) {
                rc = RC_NDECL;
            } else {
                char cbuf[30];
                for (;;) {
                    rqx_nextrow(stmt);
                    rc = stmt->ca->sqlcode;
                    if (rc) {
                        if (rc == RC_NOTFOUND && !items.isEmpty())
                            rc = 0;
                        break;
                    }
                    exprstack_t *e1 = rqx_nexttoken(0, stmt);
                    if (!e1) {
                        rc = RC_CRNGE;
                        break;
                    }
                    const QString col1 = QString::fromLocal8Bit(rxu_tostring(e1, cbuf, nullptr)).trimmed();
                    if (coded) {
                        exprstack_t *e2 = rqx_nexttoken(1, stmt);
                        if (!e2) {
                            rc = RC_CRNGE;
                            break;
                        }
                        const QString col2 = QString::fromLocal8Bit(rxu_tostring(e2, cbuf, nullptr)).trimmed();
                        if (!col1.isEmpty() && !col2.isEmpty())
                            items.append({col1, col2});
                    } else if (!col1.isEmpty()) {
                        items.append({QString(), col1});
                    }
                }
            }
        }
        rqx_freestatement(stmt);
        break;
      }
      default:
        return RC_EXSTX;
    }
    return rc;
}

} // namespace

void sqsl_numrows(int rows, execinfo_t *) {
    runner *r = qobject_cast<runner *>(QThread::currentThread());

    if (r)
        emit r->showStatus("Rows processed: " + QString::number(rows));
}

int sqsl_asktouch(int touch, execinfo_t *execinfo) {
    if (touch == K_dml + K_noconf)
        return 1;

    QWidget *window = dialogParent(execinfo);
    if (!window)
        return 0;

    int result = 0;
    runOnUiThread(window, [&]() {
        if (touch == K_dml) {
            result = (QMessageBox::question(
                          window, "Confirm",
                          "Execute database modification statement?",
                          QMessageBox::Yes | QMessageBox::No,
                          QMessageBox::No) == QMessageBox::Yes) ? 1 : 0;
        } else {
            QMessageBox::warning(window, "Warning",
                                 "Database modification is not permitted.");
            result = 0;
        }
    });
    return result;
}

int sqsl_promptpasswd(int tok, int, char *txt, char *e_buf, int *len, int, execinfo_t *execinfo) {
    QWidget *window = dialogParent(execinfo);
    if (!window)
        return RC_NWNDW;
    if (!e_buf || !len || *len <= 0)
        return RC_NOMEM;

    const QString prompt = QString::fromUtf8(txt ? txt : "");
    const QString title = (tok == TOK_PROMPT) ? "Input" : "Password";
    const QLineEdit::EchoMode mode = (tok == TOK_PROMPT) ? QLineEdit::Normal : QLineEdit::Password;

    bool ok = false;
    QString text;
    runOnUiThread(window, [&]() {
        text = QInputDialog::getText(window, title, prompt, mode, QString(), &ok);
    });
    if (!ok)
        return RC_UINTR;

    return copyToExpBuf(text, e_buf, len);
}

int sqsl_picklist(int tok, int opts, char *txt, char *e_buf, int *len,
                  char *sep, char *quotes, int, execinfo_t *execinfo) {
    QWidget *window = dialogParent(execinfo);
    if (!window)
        return RC_NWNDW;
    if (!e_buf || !len || *len <= 0)
        return RC_NOMEM;

    const bool coded = (opts & TOK_CODED) != 0;
    const bool multi = (opts & TOK_MULTI) != 0;
    QString qOpen, qClose;
    if (quotes && quotes[0]) {
        qOpen = QChar::fromLatin1(quotes[0]);
        qClose = quotes[1] ? QChar::fromLatin1(quotes[1]) : qOpen;
    }
    const QString separator = sep ? QString::fromUtf8(sep) : QString();

    QVector<PickListItem> items;
    const int rc = loadPickListItems(tok, txt, coded, items);
    if (rc)
        return rc;
    if (items.isEmpty())
        return RC_NDATA;

    if (items.size() == 1)
        return copyToExpBuf(formatPickSelection(items, coded, separator, qOpen, qClose), e_buf, len);

    bool accepted = false;
    QString selectedText;
    const int maxLen = *len;

    runOnUiThread(window, [&]() {
        QDialog dialog(window);
        dialog.setWindowTitle(multi ? "Select items" : "Select item");

        QTreeWidget *tree = new QTreeWidget(&dialog);
        tree->setRootIsDecorated(false);
        tree->setUniformRowHeights(true);
        tree->setAlternatingRowColors(true);
        tree->setAllColumnsShowFocus(true);
        tree->setSelectionMode(multi ? QAbstractItemView::ExtendedSelection
                                     : QAbstractItemView::SingleSelection);
        if (coded) {
            tree->setColumnCount(2);
            tree->setHeaderLabels({"Code", "Description"});
        } else {
            tree->setColumnCount(1);
            tree->setHeaderHidden(true);
        }

        for (int i = 0; i < items.size(); ++i) {
            const PickListItem &entry = items.at(i);
            QTreeWidgetItem *row = coded
                ? new QTreeWidgetItem(tree, QStringList{entry.code, entry.desc})
                : new QTreeWidgetItem(tree, QStringList{entry.desc});
            row->setData(0, Qt::UserRole, i);
        }
        if (coded)
            tree->resizeColumnToContents(0);
        tree->header()->setStretchLastSection(true);
        if (QTreeWidgetItem *first = tree->topLevelItem(0)) {
            tree->setCurrentItem(first);
            first->setSelected(true);
        }

        QDialogButtonBox *buttons = new QDialogButtonBox(
            QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);

        auto tryAccept = [&]() {
            QVector<PickListItem> chosen;
            for (int i = 0; i < tree->topLevelItemCount(); ++i) {
                QTreeWidgetItem *row = tree->topLevelItem(i);
                if (row->isSelected())
                    chosen.append(items.at(row->data(0, Qt::UserRole).toInt()));
            }
            if (chosen.isEmpty()) {
                if (QTreeWidgetItem *cur = tree->currentItem())
                    chosen.append(items.at(cur->data(0, Qt::UserRole).toInt()));
            }
            if (chosen.isEmpty()) {
                dialog.reject();
                return;
            }
            const QString formatted = formatPickSelection(chosen, coded, separator, qOpen, qClose);
            if (formatted.toUtf8().size() >= maxLen) {
                QMessageBox::warning(&dialog, "Selection too large",
                                     "Selected values exceed the expansion buffer size.");
                return;
            }
            selectedText = formatted;
            dialog.accept();
        };

        QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, tryAccept);
        QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        QObject::connect(tree, &QTreeWidget::itemDoubleClicked, &dialog,
                         [&](QTreeWidgetItem *, int) { tryAccept(); });

        QVBoxLayout *layout = new QVBoxLayout(&dialog);
        layout->addWidget(tree);
        layout->addWidget(buttons);
        dialog.resize(coded ? 520 : 420, 360);
        accepted = (dialog.exec() == QDialog::Accepted);
    });

    if (!accepted)
        return RC_UINTR;

    return copyToExpBuf(selectedText, e_buf, len);
}

// code editor

codeEditor::codeEditor(Role role, QWidget *parent) : QTextEdit(parent),
    lineNumbers(NULL), role(role) {
    setAcceptRichText(false);
    setReadOnly(!isScript());
    QPalette p = palette();
    p.setColor(QPalette::Base, COLOUR_BKG);
    p.setColor(QPalette::Text, COLOUR_FONT);
    setPalette(p);

    if (isScript()) {
        lineNumbers = new lineNumberArea(this);
        connect(document(), SIGNAL(blockCountChanged(int)), this, SLOT(updateLineNumberAreaWidth()));
        connect(document()->documentLayout(), &QAbstractTextDocumentLayout::update,
                lineNumbers, [this] { lineNumbers->update(); });
        connect(this, SIGNAL(cursorPositionChanged()), this, SLOT(highlightCurrentLine()));
        updateLineNumberAreaWidth();
        highlightCurrentLine();
    }
}

bool codeEditor::isScript() const {
    return role == Script;
}

bool codeEditor::isHtml() const {
    return !htmlBody.isEmpty();
}

const QString &codeEditor::htmlSource() const {
    return htmlDocument;
}

void codeEditor::setOutput(const QString &output, bool html, const HtmlWrapper &wrapper) {
    htmlBody = html ? output : QString();
    htmlDocument.clear();
    setLineWrapMode(isHtml() ? QTextEdit::WidgetWidth : QTextEdit::NoWrap);
    document()->setDefaultFont(isHtml() ? font()
        : QFontDatabase::systemFont(QFontDatabase::FixedFont));
    if (isHtml()) {
        applyHtmlWrapper(wrapper);
    } else {
        setPlainText(output);
        document()->setModified(!output.isEmpty());
    }
}

void codeEditor::applyHtmlWrapper(const HtmlWrapper &wrapper) {
    if (!isHtml())
        return;

    QString wrapped = wrapper.header + htmlBody + wrapper.footer;
    if (htmlDocument == wrapped)
        return;

    htmlDocument = wrapped;
    setHtml(htmlDocument);
    document()->setModified(true);
}

void codeEditor::highlightCurrentLine() {
    QList<QTextEdit::ExtraSelection> extraSelections;

    if (!isReadOnly()) {
        QTextEdit::ExtraSelection selection;

        selection.format.setBackground(COLOUR_HILITE);
        selection.format.setProperty(QTextFormat::FullWidthSelection, true);
        selection.cursor = textCursor();
        selection.cursor.clearSelection();
        extraSelections.append(selection);
    }
    setExtraSelections(extraSelections);
}

void codeEditor::updateLineNumberAreaWidth() {
    if (!lineNumbers)
        return;

    int digits = 1;
    for (int blocks = document()->blockCount(); blocks >= 10; blocks /= 10)
        ++digits;

#if QT_VERSION >= QT_VERSION_CHECK(5, 11, 0)
    int width = 3 + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;
#else
    int width = 3 + fontMetrics().width(QLatin1Char('9')) * digits;
#endif

    setViewportMargins(width, 0, 0, 0);
    QRect cr = contentsRect();
    lineNumbers->setGeometry(QRect(cr.left(), cr.top(), width, cr.height()));
    lineNumbers->update();
}

void codeEditor::keyPressEvent(QKeyEvent *event) {
    const auto modifiers = event->modifiers() & ~Qt::KeyboardModifiers(Qt::KeypadModifier);
    if (isScript() && !isReadOnly() &&
        (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) &&
        (modifiers == Qt::ControlModifier || modifiers == Qt::ShiftModifier ||
         (modifiers == Qt::MetaModifier && event->matches(QKeySequence::InsertLineSeparator)))) {
        // Map Control, Meta and Shift Enter to Enter so that line numbers are handled correctly
        event->setModifiers(event->modifiers() & Qt::KeypadModifier);
    }
    QTextEdit::keyPressEvent(event);
}

void codeEditor::resizeEvent(QResizeEvent *e) {
    QTextEdit::resizeEvent(e);
    updateLineNumberAreaWidth();
}

void codeEditor::scrollContentsBy(int dx, int dy) {
    QTextEdit::scrollContentsBy(dx, dy);
    if (lineNumbers)
        lineNumbers->update();
}

void codeEditor::lineNumberAreaPaintEvent(QPaintEvent *event) {
    QPainter painter(lineNumbers);
    painter.fillRect(event->rect(), COLOUR_BKG);
    painter.setPen(COLOUR_LINES);

    QTextBlock block = cursorForPosition(QPoint(0, event->rect().top())).block();
    QAbstractTextDocumentLayout *layout = document()->documentLayout();
    int offset = verticalScrollBar()->value();
    while (block.isValid()) {
        QRectF rect = layout->blockBoundingRect(block).translated(0, -offset);
        if (rect.top() > event->rect().bottom())
            break;
        if (block.isVisible() && rect.bottom() >= event->rect().top())
            painter.drawText(0, (int) rect.top(), lineNumbers->width(), fontMetrics().height(),
                             Qt::AlignRight, QString::number(block.blockNumber() + 1));
        block = block.next();
    }
}
