/*
        QTDEMO.h  -  defines for qt demo application

        The Structured Query Scripting Language
        Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

        Initial release: Aug 21
        Current release: Dec 26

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

#ifndef QTDEMO_H
#define QTDEMO_H

#include <QMainWindow>
#include <QMessageBox>
#include <QErrorMessage>
#include <QFileDialog>
#include <QToolBar>
#include <QTabBar>
#include <QToolButton>

#include <QThread>

#include <QPainter>
#include <QTextBlock>
#include <QPointer>
#include <QSettings>
#include <QTextEdit>

#include "csqpc.h"

#ifdef NT
#define KEY_MODIFIER Qt::ALT
#else
#define KEY_MODIFIER Qt::CTRL
#endif

struct HtmlWrapper {
    QString header;
    QString footer;
};

class codeEditor: public QTextEdit {
    Q_OBJECT

public:
    enum Role { Script, Results };

    codeEditor(Role role, QWidget *parent = 0);

    void lineNumberAreaPaintEvent(QPaintEvent *event);
    bool isScript() const;
    bool isHtml() const;
    const QString &htmlSource() const;
    QString filePath;
    QPointer<codeEditor> results;
    void setOutput(const QString &output, bool html, const HtmlWrapper &wrapper);
    void applyHtmlWrapper(const HtmlWrapper &wrapper);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void scrollContentsBy(int dx, int dy) override;

private slots:
    void updateLineNumberAreaWidth();
    void highlightCurrentLine();

private:
    QWidget *lineNumbers;
    Role role;
    QString htmlBody;
    QString htmlDocument;
};

class lineNumberArea: public QWidget {
public:
    lineNumberArea(codeEditor *editor): QWidget(editor) {
        this->editor = editor;
    }

protected:
    void paintEvent(QPaintEvent *event) override {
        editor->lineNumberAreaPaintEvent(event);
    }

private:
    codeEditor *editor;
};

typedef struct runnerenv {
    fgw_loc_t *vars, txtvar;
} runnerenv_t;

class runner: public QThread {
    Q_OBJECT

public:
    runner(runnerenv_t *env, const QByteArray &query, int flags, int width, QWidget *parent = nullptr);
    void run() override;
    bool outputIsHtml() const;

private:
    execinfo_t execinfo;
    runnerenv_t *env;
    QByteArray query;
    int flags;
    int width;

signals:
    void showStatus(QString);
    void runnerId(void *);
};

namespace Ui {
    class mainWindow;
}

class mainWindow: public QMainWindow {
    Q_OBJECT

public:
    explicit mainWindow(fgw_loc_t *vars, char *inFile, QWidget *parent = 0);
    ~mainWindow();
    
private:
    Ui::mainWindow *ui;
    QTabWidget* tabs;
    int untitledCount;
    int width;
    QAction *runMenuAction;
    QAction *runBarAction;
    QAction *stopMenuAction;
    QAction *stopBarAction;
    QAction *htmlAction;
    QAction *nonTableWidthAction;
    QSettings settings;
    HtmlWrapper htmlWrapper;
    QPointer<QDialog> htmlWrapperEditor;
    runner *executionThread;
#ifndef NT
    pthread_t runnerThreadId{};
    bool hasRunnerThreadId = false;
#endif
    codeEditor *runningTab;
    runnerenv env;

    int addTab(codeEditor *, const QString &);
    codeEditor *editorAt(int index) const;
    bool saveToFile(const QString &filepath);
    void editHtmlWrapper();
    void syncSettings();
    void showTabContextMenu(const QPoint &position);
    void setTabToolTip();
    void setRunning(codeEditor *editor);

    void closeEvent(QCloseEvent*) override;

private slots:
    void createFile();
    void openFile();
    void openFile(const QString&);
    bool saveFile();
    bool saveFileAs();
    bool saveAllFiles();
    void closeFile();
    bool closeAllFiles();
    void closeTab(int);
    void switchTab(int);
    void closeWindow();
    void execute();
    void cancel();

    void slotCut();
    void slotCopy();
    void slotPaste();
    void slotSelectAll();
    void slotUndo();

    void completeExecution();
};
#endif // QTDEMO_H
