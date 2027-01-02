<a name="FGWLANGREF"></a>

# Structured Query Scripting Language Reference

SQSL is essentially an augmented SQL with a number of feautures borrowed from various
sources among which awk, sh, perl and x4GL. The actual interpreter is in fact
implemented as an SQL preinterpreter: as such it will pass to the engine in use anything
that it cannot handle directly and that it does not readily recognise as incorrect. This
makes it somewhat hard to define the entire syntax of the language, as it is dependent
on the engine the interpreter is connected to. We will therefore describe the features
above and beyond SQL:

- Statements
  - [Connection related statements](#stmt_connection)
  - [Control statements](#stmt_control)
  - [SQL statements](#stmt_sql)
  - [Simple statements](#stmt_simple)
- Clauses
  - [Expressions](#clause_expr)
  - [Assignments](#clause_assignment)
  - [Pattern clause](#clause_pattern)
  - [Using clause](#clause_using)
  - [Connection clause](#clause_conn)
  - [Aggregate clause](#clause_aggregate)
  - [SQL redirection clause](#clause_redir)
  - [Storage clause](#clause_storage)
  - [Format clause](#clause_format)
- [Syntax Variations](#syntax_variations)
- [Expansion facility](#FGWEXPREF)

<a name="stmt_connection"></a>

## Connection related statements

<pre>CONNECT TO <a href="#clause_expr">&lt;expression&gt;</a>
  [ SOURCE <a href="#clause_identifier">&lt;source name&gt;</a> ]
  [ AS <a href="#clause_expr">&lt;expression&gt;</a> ]
  [ USER <a href="#clause_expr">&lt;expression&gt;</a>
    USING <a href="#clause_expr">&lt;expression&gt;</a> ]
  [ &lt;source specific options&gt; ];</pre>

<pre>DISCONNECT <a href="#clause_expr">&lt;expression&gt;</a>;</pre>

<pre>SET CONNECTION [ DEFAULT [ SOURCE <a href="#clause_identifier">&lt;source name&gt;</a> ] | <a href="#clause_expr">&lt;expression&gt;</a> ];</pre>

Sources are implemented as shared objects. Currently there are two sources for Informix
engines and three for DB2. All other supported engines only have one.

Details about supported sources can be found in the `doc` directory in the source.

The interpreter sports the concept of `'current source'`, which is the source selected
by the latest `CONNECT` statement explicitely naming a source. Further `CONNECT`
statements not specifically selecting a source will use the current source.

Connections are named, which means that no two connections can share the same name, even
when they are related to different sources. Connections can be renamed via the `AS`
clause, which can be used to allow connections to two identically named identifiers
residing on two different sources. Bear in mind that not all database engines support
connection synonyms, which means that, even renaming connections, SQSL cannot help
getting past the vendor's inability to connect multiple times from the same client to
the same database identifier. [`Fork`](#clause_function) a child instead.

Certain database engines also sport the concept of a `DEFAULT`, unnamed, connection.
This is a connection that gets automatically established upon receiving any sql
statement. Default connections, if supported by the source, cannot be explicitely
connected to or disconnected, but they can be set as current.

The initial current SQSL source is the IFMX one or the POSTGRES one, depending how the
runner had been built. If built in IFMX mode, the initial connection is the IFMX default
connection, which is not physically established until a statement is passed to the
engine. If built in POSTGRES mode, there isn't a default connection, as PostgreSQL does
not support one.

<a name="stmt_control"></a>

## Control statements

<pre>FOREACH [ [ [ [ <a href="#clause_identifier">&lt;identifier&gt;</a> CURSOR [ WITH HOLD ] FOR | WITH HOLD ] ] &lt;select statement&gt; |
            &lt;execute procedure&gt; ] [ <a href="#clause_using">&lt;using clause&gt;</a> ] [ <a href="#clause_conn">&lt;connection clause&gt;</a> ] |
          EXECUTE <a href="#clause_variable">&lt;variable&gt;</a> [ <a href="#clause_using">&lt;using clause&gt;</a> ] |
          [ INPUT FROM <a href="#clause_expr">&lt;expression&gt;</a> |
            READ FROM <a href="#clause_expr">&lt;expression&gt;</a> |
            PIPE FROM <a href="#clause_expr">&lt;expression&gt;</a> ] <a href="#clause_pattern">&lt;pattern clause&gt;</a> ]
    [ <a href="#clause_aggregate">&lt;aggregate clause&gt;</a> ] [ <a href="#clause_storage">&lt;storage clause&gt;</a> ] [ <a href="#clause_format">&lt;format clause&gt;</a> ];
    [ &lt;statement list&gt; | BREAK | CONTINUE ];
END FOREACH;</pre>

<pre>CLONE <a href="#clause_expr">&lt;expression&gt;</a> INTO <a href="#clause_variable">&lt;variable&gt;</a>, <a href="#clause_variable">&lt;variable&gt;</a>;
    [ &lt;statement list&gt; | BREAK | CONTINUE ];
[ PARENT;
    [ &lt;statement list&gt; | BREAK | CONTINUE ]; ]
END CLONE;</pre>

<pre>WAIT FOR <a href="#clause_exprlist">&lt;expression list&gt;</a> INTO <a href="#clause_variable">&lt;variable&gt;</a>, <a href="#clause_variable">&lt;variable&gt;</a>;
    [ &lt;statement list&gt; | BREAK | CONTINUE ];
END WAIT;</pre>

<pre>FOR <a href="#clause_variable">&lt;variable&gt;</a> IN <a href="#clause_exprlist">&lt;expression list&gt;</a>;
    [ &lt;statement list&gt; | BREAK | CONTINUE ];
END FOR;</pre>

<pre>WHILE <a href="#clause_expr">&lt;expression&gt;</a>;
    [ &lt;statement list&gt; | BREAK | CONTINUE ];
END WHILE;</pre>

<pre>IF <a href="#clause_expr">&lt;expression&gt;</a>;
    &lt;statement list&gt;
[ ELSE IF <a href="#clause_expr">&lt;expression&gt;</a>;
    &lt;statement list&gt;
... ]
[ ELSE;
    &lt;statement list&gt; ]
END IF;</pre>

<pre>CASE [ <a href="#clause_expr">&lt;expression&gt;</a> ]
WHEN <a href="#clause_exprlist">&lt;expression list&gt;</a> THEN
    &lt;statement list&gt;
[ WHEN <a href="#clause_exprlist">&lt;expression list&gt;</a> THEN
    &lt;statement list&gt;
... ]
[ ELSE;
    &lt;statement list&gt; ]
END CASE;</pre>

<pre>DEFINE FUNCTION <a href="#clause_identifier">&lt;identifier&gt;</a> ( [ <a href="#clause_identifier">&lt;identifier&gt;</a> [, <a href="#clause_identifier">&lt;identifier&gt;</a>... ] ] );
    [ &lt;statement list&gt; | RETURN [ <a href="#clause_exprlist">&lt;expression list&gt;</a> ]; ]
END FUNCTION;</pre>

```sql
BEGIN IMMEDIATE;
    <statement list>
END IMMEDIATE;
```

<pre>BEGIN COMPOUND;
    &lt;statement list&gt;
END COMPOUND [ <a href="#clause_conn">&lt;connection clause&gt;</a> ];</pre>

Few surprises on how the control statements work:

- The `CLONE` statement forks [`<expression>`](#clause_expr)
  children, each executing the same code up to the `PARENT` clause (or the end of the
  loop, if none is specified). At each iteration, the current child number and its
  process id are stored in the two target variables respectively. The `PARENT` clause
  can be used to specify parent actions for each spawned child, like error checking.  
  As you would expect, the number of children forked must cast to an integer and must be
  greater than zero. There is currently a limit of 128 children forked by any one
  statement.
- The `WAIT FOR` statement waits for each child whose process id is specified in the
  [`<expression list>`](#clause_exprlist). At each iteration
  the return code and process id are stored in the two target variables.
- `COMPOUND` and `IMMEDIATE` code blocks skip SQSL parsing altogether and just pass the
  enclosed statements to the engine, the former as a single block, the latter one at a
  time.
- `WHILE` loops reevaluate [expansions](#FGWEXPREF) that are part of the
  [expression clause](#clause_expr) at every iteration
- `FOR`'s [expression list](#clause_expr) is determined at the beginning of the loop and
  does not change with subsequent iterations, as in the bourne shell or awk, but unlike
  perl's `FOREACH`
- Unlike the korn shell, awk or perl, it is perfectly fine to have
  [hash elements](#clause_variable) as `FOR`, `FOREACH`, `CLONE` and `WAIT FOR` loops
  target variables. These are determined at each iteration, so be mindful of side
  effects that may be introduced by the [aggregate clause](#clause_aggregate) or the
  code inside the loop blocks.
- loops can be terminated through the `BREAK` statement, or their reminder be skipped
  with the `CONTINUE` statement.
- When using the optional `;`-less form of `ELSE`, an `IF` immediately following
  `ELSE` (even on the next line or separated only by `{ ... }` comments) is
  parsed as `ELSE IF` (`ELIF`) and does not open a nested `IF` block. Write
  `ELSE;` whenever the `ELSE` branch starts with a nested `IF` (otherwise the
  extra `END IF` later fails with a syntax error).
- `DEFINE FUNCTION` stores a user-defined function in a separate function
  namespace, so functions can share names with scalars
  and hashes, be redefined, be removed with `DISPOSE FUNCTION name;`, be
  inherited by forked children, and be preserved if variable storage is saved
  and restored. Unquoted function and parameter names are case-insensitive;
  backtick identifiers preserve case.
- Expansions (`<+... +>`) inside a function body are captured verbatim and
  evaluated each time the function is called rather than when it is defined.
- The variable namespace is global, so existing variables are visible and
  mutable inside a function body. Parameters shadow outer variables of the same
  name and are restored on return, and any new root-level variable created
  inside the function body is discarded automatically when the function returns.
- Functions can be invoked as expressions (e.g. `LET r = f(x);`) or via
  `EXECUTE f(x) [RETURNING a, b];`.
  Parentheses are required even for zero-argument user-defined calls (`f()`),
  because a bare name is a variable reference in expressions and a
  prepared-statement handle in `EXECUTE`; calling an undefined or disposed
  function raises an error. Parameter counts and `RETURNING` counts must match (an `EXECUTE`
  without `RETURNING` only succeeds when the function falls off the end or
  executes a bare `RETURN;`). In expressions, falling off the end or executing
  a bare `RETURN;` raises an error. Nesting depth is capped at 64.
- Runtime settings — `WHENEVER ERROR`, `OUTPUT FORMAT`, `OUTPUT WIDTH`,
  output stream redirection (`OUTPUT TO` / `WRITE TO` / `APPEND TO` /
  `PIPE TO`), and `ERROR LOG TO` — are inherited on entry and localized to the
  function call (changes made inside the function do not affect the caller;
  any non-internal output stream left open by the function is closed on
  return). `sqlca` and `errno` are propagated back to the caller.
- Note that `DEFINE FUNCTION` cannot be nested inside another `DEFINE FUNCTION`
  or `CREATE FUNCTION`/`CREATE PROCEDURE` block. A `DEFINE FUNCTION` inside a
  skipped branch (such as `IF 0`) is parsed without registering the function.

<a name="stmt_sql"></a>

## SQL statements

<pre>[ &lt;select statement&gt; | &lt;execute procedure&gt; ]
   [ <a href="#clause_using">&lt;using clause&gt;</a> ]
   [ <a href="#clause_conn">&lt;connection clause&gt;</a> ]
   [ <a href="#clause_aggregate">&lt;aggregate clause&gt;</a> ]
   [ [ <a href="#clause_storage">&lt;storage clause&gt;</a> ] [ <a href="#clause_format">&lt;format clause&gt;</a> ] |
     [ <a href="#clause_redir">&lt;redirection clause&gt;</a> ] ];</pre>

<pre>[ &lt;insert statement&gt; | &lt;delete statement&gt; | &lt;update statement&gt; | &lt;select into temp&gt; ]
   [ <a href="#clause_using">&lt;using clause&gt;</a> ]
   [ <a href="#clause_conn">&lt;connection clause&gt;</a> ];</pre>

<pre>&lt;other SQL&gt;
   [ <a href="#clause_conn">&lt;connection clause&gt;</a> ];</pre>

By and large you are expected to be familiar with the statements above, with the
exception, that is, of the interesting stuff: all those little extra clauses. These are
described below, each in its own little section.

<a name="stmt_simple"></a>

## Simple statements

<pre>LET <a href="#clause_assignment">&lt;assignment clause&gt;</a>;</pre>

<pre>STORE <a href="#clause_exprlist">&lt;expression list&gt;</a> INTO <a href="#clause_variable">&lt;variable&gt;</a> [<a href="#clause_cast">&lt;type cast&gt;</a>]
   [, <a href="#clause_variable">&lt;variable&gt;</a> [<a href="#clause_cast">&lt;type cast&gt;</a>]... ];</pre>

<pre>DISPOSE [ FUNCTION <a href="#clause_identifier">&lt;identifier&gt;</a> | <a href="#clause_variable">&lt;variable&gt;</a> ];</pre>

<pre>EXECUTE <a href="#clause_function">&lt;function&gt;</a>
   [ ( <a href="#clause_exprlist">&lt;expression list&gt;</a> ) ]
   [ RETURNING <a href="#clause_variable">&lt;variable&gt;</a> [<a href="#clause_cast">&lt;type cast&gt;</a>]
      [, <a href="#clause_variable">&lt;variable&gt;</a> [<a href="#clause_cast">&lt;type cast&gt;</a>]... ] ];</pre>

<pre>DISPLAY <a href="#clause_exprlist">&lt;expression list&gt;</a> [ <a href="#clause_format">&lt;format clause&gt;</a> ];</pre>

<pre>APPEND TO [ <a href="#clause_expr">&lt;expression&gt;</a> | DEFAULT ];</pre>

<pre>[ OUTPUT | WRITE | PIPE ] TO <a href="#clause_expr">&lt;expression&gt;</a>;</pre>

```sql
OUTPUT FORMAT [ PLAIN | HTML ];
```

<a name="width"></a>

<pre>OUTPUT WIDTH <a href="#clause_expr">&lt;expression&gt;</a>;</pre>

<pre>[ INPUT | READ | PIPE ] FROM <a href="#clause_expr">&lt;expression&gt;</a>
   [ <a href="#clause_pattern">&lt;pattern clause&gt;</a> ]
   [ <a href="#clause_aggregate">&lt;aggregate clause&gt;</a> ]
   [ [ <a href="#clause_storage">&lt;storage clause&gt;</a> ] [ <a href="#clause_format">&lt;format clause&gt;</a> ] |
     [ <a href="#clause_redir">&lt;redirection clause&gt;</a> ] ];</pre>

<pre>PREPARE <a href="#clause_variable">&lt;variable&gt;</a> FROM &lt;sql statement&gt;
   [ <a href="#clause_using">&lt;using clause&gt;</a> ]
   [ <a href="#clause_conn">&lt;connection clause&gt;</a> ]
   [ <a href="#clause_aggregate">&lt;aggregate clause&gt;</a> ]
   [ <a href="#clause_storage">&lt;storage clause&gt;</a> ]
   [ <a href="#clause_format">&lt;format clause&gt;</a> ];</pre>

<pre>EXECUTE <a href="#clause_variable">&lt;variable&gt;</a>
   [ <a href="#clause_using">&lt;using clause&gt;</a> ]
   [ <a href="#clause_conn">&lt;connection clause&gt;</a> ]
   [ <a href="#clause_aggregate">&lt;aggregate clause&gt;</a> ]
   [ [ <a href="#clause_storage">&lt;storage clause&gt;</a> ] [ <a href="#clause_format">&lt;format clause&gt;</a> ] |
     [ <a href="#clause_redir">&lt;redirection clause&gt;</a> ] ];</pre>

<pre>FREE <a href="#clause_expr">&lt;expression&gt;</a>;</pre>

<pre>EXIT [ <a href="#clause_expr">&lt;expression&gt;</a> ];</pre>

```sql
WHENEVER ERROR [ CONTINUE | STOP ];
```

<pre>ERROR LOG TO <a href="#clause_expr">&lt;expression&gt;</a>;</pre>

`LET` and `DISPLAY` are self explatory. `STORE` performs multiple assignments. The only
issue worth noting is that while the [expansion facility](#FGWEXPREF) on its own is
already capable of fairly unpredictable side effects, couple it with the `LET`
statements and things could become pretty nasty.

`EXECUTE <function>` is the equivalent of x4GL's `CALL` (`CALL` is used to execute
procedures in many SQL implementations, hence the use of `EXECUTE`). `EXECUTE <variable>`
executes a previously prepared statement (accepting simple variables and hash elements).
SQL `EXECUTE FUNCTION` and `EXECUTE PROCEDURE` statements are passed through to the
connected engine as before.

`DISPOSE` physically obliterates items from the [storage space](#clause_variable). You
can `DISPOSE` of anything: scalars, hashes, or even hash subsets.

`APPEND`, `OUTPUT`, `WRITE` and `PIPE TO` all instruct the interpreter to redirect its
output. The expression passed to `APPEND` and `OUTPUT` is a name of a file (`OUTPUT`
will truncate it, `APPEND` will add to it), while `PIPE`, as you would expect, pipes the
output to a child process.  
In case of failure, the output is redirected to the default stream, and the reason of
the failure can be inspected via `DBINFO("errno")`.  
`APPEND TO DEFAULT` causes the new output generated by the interpreter to be added to
the default stream, which in the case of the demo application is the viewer display, but
can be defined to be a [file or pipe](4wrcsqll.htm#sql_execute2).  
`WRITE` writes to a stream previously obtained with `FOPEN()` or `POPEN()`. Upon
switching to a different output, the stream is not closed.

Conversely, `INPUT`, `READ` and `PIPE FROM` read data from a file, a stream, or a pipe

Streams can be opened and closed via the `FOPEN`, `POPEN` and `SCLOSE` functions. Custom
streams can even be created via skillfull combinations of the
arbitrary stream interface and the
[external function API](#clause_ext_function).

`PREPARE`, `EXECUTE` and `FREE` have not been inplemented in aid to dynamic sql (use the
[expansion facility](#FGWEXPREF) instead), but rather to improve performance of sql
repeatedly used.

Both the `PREPARE` and `EXECUTE` statements offer
[`USING`](#clause_using),
[`AGGREGATE`](#clause_aggregate) and
[`INTO`](#clause_storage) clauses, however with the former
placeholders, aggregates and storage are determined once and for all at prepare time
(plus: it's fast(er)), while the latter allows multiple executions of the same statement
using different placeholders agregates and targets (plus: it's flexible).

Be aware, however, that in both cases expressions will be evaluated at execution time,
so watch out for those pesky side effects.

`OUTPUT FORMAT` switches between HTML and plain text outputs

`OUTPUT WIDTH` determines the width of the output produced. Valid values are `NULL`, 0
and positive integers, where `NULL` produces tabular output (HTML mode only), 0 means no
wrap, and positive integers set a report width.  
Note that the runner can keep track of nested loops, and in tabular mode, it will place
the output of nested statements in table cells in the current row.

`EXIT` behaves very much like x4GL's or bourne shell's `exit` however, note that it has
different meanings depending whether the process is the result of a `FORK` (the process
terminates) or not (the script terminates and the process resumes normal operation).

<a name="clause_identifier"></a>

## Identifiers

Identifiers start with an alphabetic character and continue with alphabetic characters,
digits or underscores. Indentifiers are not case sensitive.  
A larger character set is allowed and case sensitivenes is enforced when the identifier
is enclosed in backticks (`` ` ``) or double quotes. Backticks are always accepted
regardless of `DELIMIDENT` (double a backtick to include a literal one). Double quotes
only have this special meaning when the environmental variable `DELIMIDENT` is set,
otherwise they just introduce string constants. Note that backticks are specific to
SQSL itself, not to the SQL dialect of the connected engine — in actual SQL
statements, quote identifiers using the syntax supported by the target engine.

<a name="clause_variable"></a>

## Variables

Variables are dynamic and typed, ie they spring into existence when first referenced and
change type at every new assignment (either by means the
[simple statements](#stmt_simple) or the [storage clause](#clause_storage)) as the case
needs be.

Variables come in two flavours: scalars and hashes. Hashes elements can too be scalar or
hashes, thereby allowing jagged hashes.  
Hashes and scalars share the same namespace, which means that you are not allowed to use
a hash where a scalar is expected, nor can you try to make a hash a scalar by assigning
to it a scalar value ([`DISPOSE`](#stmt_simple) is your friend).

Hashes are subscripted with an expression list enclosed in square brackets:

[`<variable>`](#clause_identifier)`[`[`<expression>`](#clause_expr) `[,` [`<expression>`](#clause_expr)`...]]`

<a name="clause_expr"></a>

## Expressions

Just like in any other language, expressions are used to aggregate data. They fall
broadly in the following categories

### Constants

| Constant | Syntax |
| --- | --- |
| Integer constants | `[0..9]+` |
| Float or decimal constants | `[0..9]+.[0..9]+[E[+\|-][0..9]+]` |
| String constants | `'<character>...'` or, if `DELIMIDENT` is not set, `"<character>..."` |
| `NULL` |  |

### [Variables](#clause_variable)

### String Expressions

| Syntax | Description |
| --- | --- |
| [`<expression>`](#clause_expr) `CLIPPED` | The `CLIPPED` postfix operator removes trailing blanks from the operand. |
| [`<expression>`](#clause_expr) `SPACES` | The `SPACES` postfix operator generates a string of spaces long as specified in the operand, taken as an integer expression. |
| [`<expression>`](#clause_expr) `PICTURE` [`<expression>`](#clause_expr) | The `PICTURE` infix operator takes an expression and a string expression and returns a string representing the first expression formatted according to the [specification](#clause_picture) of the second expression. |

### Interval Expressions

| Syntax |
| --- |
| [`<expression>`](#clause_expr) `UNITS [YEAR\|MONTH\|DAY\|HOUR\|MINUTE\|SECOND\|FRACTION]` |

<a name="clause_cast"></a>

### Expression casting

| Syntax | Description |
| --- | --- |
| [`<expression>`](#clause_expr)`::[INT[EGER]\|FLOAT\|DEC[IMAL]\|MONEY\|DATE\|DATETIME [`[`<qualifier>`](#clause_qual)`]\|INTERVAL [`[`<qualifier>`](#clause_qual)`]\|STRING\|BYTE]` | Currently only `NULL` expressions can be cast to `BYTE`. |

### Arithmetic Expressions

| Syntax | Description |
| --- | --- |
| [`<expression>`](#clause_expr) `[+\|-\|*\|/]` [`<expression>`](#clause_expr) | Datetime and interval arithmetics extend datetime and interval expression qualifiers as necessary. |

### Boolean Expressions

| Syntax |
| --- |
| [`<expression>`](#clause_expr) `[=\|<>\|>\|>=\|<\|<=]` [`<expression>`](#clause_expr) |
| [`<boolean expression>`](#clause_expr) `[AND\|OR]` [`<boolean expression>`](#clause_expr) |
| `NOT` [`<boolean expression>`](#clause_expr) |
| [`<expression>`](#clause_expr) `[NOT] IN (`[`<expression list>`](#clause_exprlist)`)` |
| [`<expression>`](#clause_expr) `[NOT] BETWEEN` [`<expression>`](#clause_expr) `AND` [`<expression>`](#clause_expr) |
| [`<expression>`](#clause_expr) `[NOT] LIKE` [`<string expression>`](#clause_expr) `[ESCAPE` [`<string expression>`](#clause_expr)`]` |
| [`<expression>`](#clause_expr) `[NOT] MATCHES` [`<string expression>`](#clause_expr) `[ESCAPE` [`<string expression>`](#clause_expr)`]` |
| [`<expression>`](#clause_expr) `[NOT] REGEXP LIKE` [`<string expression>`](#clause_expr) |
| [`<expression>`](#clause_expr) `IS [NOT] NULL` |

### Functions

| Syntax |
| --- |
| [`<function>`](#clause_function) `[([`[`<expression list>`](#clause_exprlist)`])]` |

### Conditional Expressions

| Syntax |
| --- |
| `CASE` [`<expression>`](#clause_expr) `WHEN` [`<expression>`](#clause_expr) `THEN` [`<expression>`](#clause_expr) `[...] [ELSE` [`<expression>`](#clause_expr)`] END` |
| `CASE WHEN` [`<boolean expression>`](#clause_expr) `THEN` [`<expression>`](#clause_expr) `[...] [ELSE` [`<expression>`](#clause_expr)`] END` |

### Expression grouping

`(`[`<expression>`](#clause_expr)`)`

<a name="clause_exprlist"></a>

## Expression lists

<pre>[ <a href="#clause_expr">&lt;expression&gt;</a> |
  <a href="#clause_expr">&lt;expression&gt;</a> <code>TO</code> <a href="#clause_expr">&lt;expression&gt;</a> |
  <a href="#clause_variable">&lt;variable&gt;</a><code>.*</code> |
  <a href="#clause_variable">&lt;variable&gt;</a><code>.[<a href="#clause_exprlist">&lt;expression list&gt;</a>]</code> |
  SPLIT <a href="#clause_expr">&lt;expression&gt;</a> <a href="#clause_pattern">&lt;pattern clause&gt;</a> |
  DISPLAYLABELS[.[<a href="#clause_exprlist">&lt;expression list&gt;</a>]] |
  COLUMNS[.[<a href="#clause_exprlist">&lt;expression list&gt;</a>]] |
][, ...]</pre>

Expression lists can include expanded hashes (denoted by the hash name followed by `.*`
or `.[`[`<expression list>`](#clause_exprlist)`]`, when only a
subset of a hash is required), and integer range expressions.

The `DISPLAYLABELS` and `COLUMNS` hash functions can be used whenever there is an active
statement to return a list of column names (subscripted as `DISPLAYLABELS[i]` /
`COLUMNS[i]`, or sliced with `.[...]`), if supported by the current source.

<a name="clause_function"></a>

## Functions

SQSL offers a range of predefined functions. [Identifiers](#clause_identifier)
representing function names are in fact reserved words.

<a name="clause_ext_function"></a>An API to implement external functions is provided.
External functions are referenced as
[`<library name>`](#clause_identifier)`:`[`<function name>`](#clause_identifier).  
The API can be used to implement functions that open arbitrary data streams.

Parameters are passed to functions via an optional [expression list;](#clause_exprlist)
enclosed in round parenthesys.

The following classes of functions are on offer:

### Algebraic, exponential, logarithmic and trigonometric

| Syntax |
| --- |
| `ABS(`[`<numeric expression>`](#clause_expr)`)` |
| `ACOS(`[`<numeric expression>`](#clause_expr)`)` |
| `ASIN(`[`<numeric expression>`](#clause_expr)`)` |
| `ATAN(`[`<numeric expression>`](#clause_expr)`)` |
| `ATAN2(`[`<numeric expression>`](#clause_expr)`,` [`<numeric expression>`](#clause_expr)`)` |
| `COS(`[`<numeric expression>`](#clause_expr)`)` |
| `EXP(`[`<numeric expression>`](#clause_expr)`)` |
| `LOG10(`[`<numeric expression>`](#clause_expr)`)` |
| `LOGN(`[`<numeric expression>`](#clause_expr)`)` |
| `MOD(`[`<integer expression>`](#clause_expr)`,` [`<integer expression>`](#clause_expr)`)` |
| `POW(`[`<numeric expression>`](#clause_expr)`,` [`<numeric expression>`](#clause_expr)`)` |
| `ROOT(`[`<numeric expression>`](#clause_expr)`,` [`<numeric expression>`](#clause_expr)`)` |
| `ROUND(`[`<numeric expression>`](#clause_expr)`[,` [`<numeric expression>`](#clause_expr)`])` |
| `SIN(`[`<numeric expression>`](#clause_expr)`)` |
| `SQRT(`[`<numeric expression>`](#clause_expr)`)` |
| `TAN(`[`<numeric expression>`](#clause_expr)`)` |
| `TRUNC(`[`<numeric expression>`](#clause_expr)`[,` [`<numeric expression>`](#clause_expr)`])` |

### Date, datetime and interval

| Syntax | Description |
| --- | --- |
| `CURRENT [`[`<qualifier>`](#clause_qual)`]` | Returns the current timestamp on the client machine. There is no guarantee that this matches what returned by the connected engines. |
| `DATE(`[`<expression>`](#clause_expr) `[,` [`<string expression>`](#clause_expr)`])` | Converts the first argument to a date. The optional second argument specifies a [pictorial representation](#clause_picture) of the input data. If this is not set, the environmental variable `DBDATE` is checked for date format. If this is unset, the default is `MM/DD/YY`. |
| `DATETIME(`[`<expression>`](#clause_expr) `[,` [`<string expression>`](#clause_expr)`]) [`[`<qualifier>`](#clause_qual)`]` | Converts the first argument to a datetime. The optional second argument specifies a [pictorial representation](#clause_picture) of the input data. If this is missing, the first argument is expected to follow ANSI SQL datetime format specifications, which are `YYYY-MM-DD HH:MM:SS.FFFF`. |
| `DAY(`[`<date expression>`](#clause_expr)`)` | Returns the day of the month from the date or datetime passed as argument. |
| `INTERVAL(`[`<expression>`](#clause_expr) `[,` [`<string expression>`](#clause_expr)`]) [`[`<qualifier>`](#clause_qual)`]` | Converts the first argument to an interval. The optional second argument specifies a [pictorial representation](#clause_picture) of the input data. If this is missing, the first argument is expected to follow ANSI SQL interval format specifications, which are `YYYY-MM` and `DD HH:MM:SS.FFFF`. |
| `MDY(`[`<integer expression>`](#clause_expr)`,` [`<integer expression>`](#clause_expr)`,` [`<integer expression>`](#clause_expr)`)` | Constructs a date from the three arguments supplied. |
| `MONTH(`[`<date expression>`](#clause_expr)`)` | Returns the month from the date or datetime passed as argument. |
| `TODAY` | Returns the current date. There is no guaranteed that this matches what returned by the connected engines. |
| `WEEKDAY(`[`<date expression>`](#clause_expr)`)` | Returns the day of the week from the date or datetime passed as argument. |
| `YEAR(`[`<date expression>`](#clause_expr)`)` | Returns the year from the date or datetime passed as argument. |

### String

| Syntax | Description |
| --- | --- |
| `ASCII(`[`<integer expression>`](#clause_expr)`)` | Converts the integer argument to a character |
| `CHAR_LENGTH(`[`<string expression>`](#clause_expr)`)` | Returns the character (as opposed to byte) length of a multybyte string. |
| `DISPLAYFORMAT[(`[`<integer expression list>`](#clause_exprlist)`, )]` | (only valid within expressions associated to an active statement) Returns a string containing a format specifier generated from the data types gathered from column list as specified in the arguments. |
| `INDEX(`[`<string expression>`](#clause_expr)`,` [`<string expression>`](#clause_expr)`)` | Returns the starting point of the second arcgument within the first argument. |
| `INITCAP(`[`<string expression>`](#clause_expr)`)` | Converts to upper case the initial character in each word in the argument. |
| `LENGTH(`[`<string expression>`](#clause_expr)`)` | Returns the length of a string. |
| `LOWER(`[`<string expression>`](#clause_expr)`)` | Converts every character in the input argument to lowercase. |
| `LPAD(`[`<string expression>`](#clause_expr)`,` [`<integer expression>`](#clause_expr) `[,` [`<string expression>`](#clause_expr)`])` | Pads the first argument to the length specified by the second argument by repeatedly prepending the pattern specified by the third. |
| `MATCH(`[`<string expression>`](#clause_expr)`,` [`<string expression>`](#clause_expr)`)` | Returns the starting point within the first argument of a string matching the regular expression in the second argument. |
| `PAD(`[`<string expression>`](#clause_expr)`,` [`<integer expression>`](#clause_expr)`)` | Construncts a string containing a repeated pattern as per first argument, and long as many characters as specified in the second. |
| `REPLACE(`[`<string expression>`](#clause_expr)`,` [`<string expression>`](#clause_expr) `[,` [`<string expression>`](#clause_expr) `[,` [`<integer expression>`](#clause_expr)`,` [`<integer expression>`](#clause_expr)`]])` | Replaces in the first argument every occurrence of the second argument with the third. The optional fourth and fifth arguments stipulate a starting point and a length. |
| `RPAD(`[`<string expression>`](#clause_expr)`,` [`<integer expression>`](#clause_expr) `[,` [`<string expression>`](#clause_expr)`])` | Pads the first argument to the length specified by the second argument by repeatedly appending the pattern specified by the third. |
| `SUBSTR(`[`<string expression>`](#clause_expr)`,` [`<integer expression>`](#clause_expr) `[,` [`<integer expression>`](#clause_expr)`])` | Extract a substring from the first argument starting at the second argument, either up to the end of the string or for the length specified by the third argument. |
| `UPPER(`[`<string expression>`](#clause_expr)`)` | Converts every character in the input argument to lowercase. |

### System

- `FORK`

  Creates a child process as in `fork(2)`. Returns the child process id to the parent
  process, 0 to the child process and -1 in case of errors, with the `DBINFO` variable
  `errno` being set to the actual error number. The child process does not inherit any
  of the parent resources, and performs an implicit `EXIT` at the end of the script.

- `GETPID`

  Returns the current process id as in `getpid(2)`.

- `EXEC(`[`<string expression>`](#clause_expr)`)`

  Executes a system command without ever returning. It maps to

  ```c
  execl("/bin/sh", "-c", command_line, NULL);
  ```

  so it handles shell expansions, etc. Sets `errno`.

- `WAIT`

  Waits for any child processes as in `wait(2)`. Returns the pid of the child that has
  just terminated. Return code and error number are returned by `DBINFO("$?")` and
  `DBINFO("errno")` respectively.

- `WAITPID(`[`<integer expression>`](#clause_expr)`)`

  Waits for a specific child to terminate as in `waitpid(2)`. Same return value and
  behaviour as `WAIT`.

- `RUN(`[`<string expression>`](#clause_expr)`)`

  Combines `FORK`, `EXEC` and `WAITPID` in one convenient call. Returns the return code
  from the child process,

- `SPAWN(`[`<string expression>`](#clause_expr)`)`

  Combines `FORK` and `EXEC`. Returns the child's process id.

- `FOPEN(`[`<string expression>`](#clause_expr)`,` [`<string expression>`](#clause_expr)`)`

  Opens a file as for `fopen (3)`. Returns a file desciptor. Sets `errno`.

- `POPEN(`[`<string expression>`](#clause_expr)`,` [`<string expression>`](#clause_expr)`)`

  Opens a pipe and forks a child process as in `popen (3)`. Returns a file descriptor.
  Sets `errno`.

- `SCLOSE(`[`<integer expression>`](#clause_expr)`)`

  Closes a file descriptor opened with either `FOPEN` or `POPEN`. Sets `errno`.

- `GETENV(`[`<string expression>`](#clause_expr)`)`

  Returns an environmetal variable value.

- `GETOPT(`[`<string expression>`](#clause_expr)`,` [`<integer expression>`](#clause_expr) `[,` [`<expression>`](#clause_expr)`... ])`

  Stateless option parser returning three values: `(opt, val, next_optind)`.
  With two arguments, reads `argc` and `argv[optind]` directly (typically
  starting at `optind = 2` to skip the executable and script name). With three
  or more arguments, indexes into the supplied argument list starting at `1`.
  Each option letter in `optstring` may be followed by `:` to require an
  argument (attached as `-dval` or separate as `-d val`). Stops at `--`
  (returning `next_optind = optind + 1`), `-`, or the first non-option
  argument, returning `(null, null, ...)`. Unknown flags (and bundled boolean
  flags such as `-ab`) return `("?", flag, optind + 1)`. Missing required
  arguments return `("?", ch, optind + 1)`, or `(":", ch, optind + 1)` if
  `optstring` starts with `:`.

- `SLEEP(`[`<integer expression>`](#clause_expr)`)`

  Suspends the scripts execution for the given number of seconds.

- `USER`

  Returns the user id. This may very well be different from what each connected engine
  would return.

- `EVAL(`[`<string expression>`](#clause_expr)`)`

  Executes the string argument and returns the output. Sets `errno`.

### Miscellaneous

- `COUNT(`[`<hash variable>`](#clause_variable)`)`

  Returns the number of elements in a hash.

- `COUNT(*)`

  (When part of the [aggregate clause](#clause_aggregate)) Returns the number of
  elements in a `INPUT`, `PIPE FROM` or `READ`statements.

- `DBINFO(`[`<string expression>`](#clause_expr)`)`

  The argument to `DBINFO` can be one of

  - `sqlca.sqlcode`, which returns the latest SQL error.
  - `sqlca.sqlerrd1` is source dependent.
  - `sqlca.sqlerrd2` is source dependent but usually returns the number of rows processed.
  - `errno` contains operating system error codes from functions that populate it.
  - `$?` provides the return code of the latest terminating child.

- `DECODE(`[`<expression>`](#clause_expr)`,` [`<when expression>`](#clause_expr)`,` [`<then expression>`](#clause_expr) `[, ...] [,` [`<else expression>`](#clause_expr)`])`

  Functional equivalent to the [`CASE` expression](#clause_expr).

- `FILETOBLOB(`[`<string expression>`](#clause_expr)`)`

  Loads a blob variable from the file in the argument.

- `FILETOTEXT(`[`<string expression>`](#clause_expr)`)`

  Loads a string variable from the file in the argument.

- `HEX(`[`<integer expression>`](#clause_expr)`)`

  Functional equivalent to [`PICTURE "%x"`](#clause_expr).

- `NVL(`[`<expression>`](#clause_expr)`,` [`<expression>`](#clause_expr)`)`

  Returns the first argument if not NULL, otherwise the second.

- `RANDOM(`[`<integer expression>`](#clause_expr)`[,` [`<integer expression>`](#clause_expr)`])`

  Generates an integer random number between 0 and the first argument. The optional
  second number seeeds the random number generator.

<a name="clause_qual"></a>

## Datetime and Interval qualifiers

- Datetimes:
  `[YEAR|MONTH|DAY|HOUR|MINUTE|SECOND|FRACTION] TO [YEAR|MONTH|DAY|HOUR|MINUTE|SECOND|FRACTION]`
- Intervals: `[YEAR|MONTH] TO [YEAR|MONTH]` or
  `[DAY|HOUR|MINUTE|SECOND|FRACTION] TO [DAY|HOUR|MINUTE|SECOND|FRACTION]`

The second qualifier unit must not be higher than the first.

<a name="clause_picture"></a>

## Formatting specifiers

These are used as part of the [`PICTURE`](#clause_expr) expression clause and
[`FORMAT`](#clause_format) clause to specify numeric, date and datetime or interval
display formats, and, for dates, datetimes and intervals, input pictures as part of the
[`PATTERN`](#clause_pattern) clause.

### Numeric

| Specifier | Description |
| --- | --- |
| `*` | Fills with asterisks any character position than would have been otherwise left blank. |
| `&` | Fills with zeroes any character position than would have been otherwise left blank. |
| `#` | Changes leading zeroes with blanks. |
| `<` | Left justifies the output. Changes leading zeroes to a null string. |
| `,` | Represents the thousand separator. Only appears if the number has four digits or more. |
| `.` | Represents the decimal separator. Only one can appear in the picture string. |
| `-` | Literal negative sign. It only appears if the number is negative. Multiple minus characters make the negative sign float to the right. |
| `+` | Literal positive sign. It only appears if the number is positive. Multiple plus characters make the positive sign float to the right. |
| `(` | Literal left parethesis, used when the number is negative. Several left paranthesis float the symbol to the right. |
| `)` | Literal symbol that appears if the number is negative. |
| `$` | Displays the currency sign. Multiple symbols float the currency sign to the right. |

Any other character is used literally.

### Date

| Specifier | Description |
| --- | --- |
| `dd` | Day of the month as a two digit number. |
| `ddd` | Day of the week as a three character string. |
| `mm` | Month as a two digit number. |
| `mmm` | Month as a three characteer string. |
| `yy` | Year as a two digit number. |
| `yyyy` | Year as a four digit number. |
| `ww` | Day of the week as a two digit number. |

Any other character is used literally.

### Datetime and interval

| Specifier | Description |
| --- | --- |
| `%b` | Abbreviated month name. |
| `%B` | Full month name. |
| `%d` | Day of the month as a two digit number. |
| `%Fn` | Fraction as a `n` digit number. |
| `%H` | Hours in 24 hours format, as a two digit number. |
| `%I` | Hours in 12 hours format, as a two digit number. |
| `%M` | Minutes as a two digit number. |
| `%m` | Month as a two digit number. |
| `%p` | AM or PM as a two character string. |
| `%S` | Seconds as a two digit number. |
| `%y` | Year as a two digit number. |
| `%Y` | Year as a four digit number. |
| `%%` | Literal percentage symbol. |

Any other character is used literally.

<a name="clause_assignment"></a>

## Assignments

<pre>[ <a href="#clause_variable">&lt;variable&gt;</a> = <a href="#clause_expr">&lt;expression&gt;</a> |
  <a href="#clause_variable">&lt;variable&gt;</a>, <a href="#clause_storage">&lt;storage list&gt;</a> = <a href="#clause_exprlist">&lt;expression list&gt;</a> |
  <a href="#clause_variable">&lt;variable&gt;</a> ::= <a href="#clause_cast">&lt;type cast&gt;</a> |
  <a href="#clause_variable">&lt;variable&gt;</a> [ + | - | * | / | || ] = <a href="#clause_expr">&lt;expression&gt;</a> ]</pre>

This is used as either part of the `LET` statement or the
[aggregate clause](#clause_aggregate). Multi-variable assignments also accept
functions returning multiple values and trailing hash expansion (e.g.
`LET a, h.* = 1, 2, 3;`).

<a name="clause_pattern"></a>

## Pattern clause

<pre>PATTERN [ <a href="#clause_expr">&lt;expression&gt;</a> |
        DELIMITED [ BY <a href="#clause_expr">&lt;expression&gt;</a> [ ESCAPE <a href="#clause_expr">&lt;expression&gt;</a> ] ] |
        REGEXP DELIMITED BY <a href="#clause_expr">&lt;expression&gt;</a> ] |
        EXTRACTOR <a href="#clause_identifier">&lt;module&gt;</a>:<a href="#clause_identifier">&lt;function&gt;</a></pre>

The `PATTERN` / `EXTRACTOR` clause specifies the format of the data read by `READ`,
`INPUT`, `PIPE FROM`, and `SPLIT`. Its use is similar to the [`FORMAT`](#clause_format)
clause.

When given a string expression, `PATTERN` parses input using the same specifiers
as [`FORMAT`](#clause_format):
- `%[flags][width][.prec]d|i|u|o|x|X`: integer (`o` octal, `x`/`X` hexadecimal).
- `%[flags][width][.prec]f|e|E|g`: floating-point number.
- `%[width]s`: string. A fixed width reads that exact number of characters
  (preserving padding). An unspecified width reads up to the next literal in the
  pattern (or end of line/input); placing it directly before another specifier
  with no literal in between is an error.
- `[picture]`: fixed-width numeric, date, or datetime picture matching the
  width of the picture string.
- Escapes `\t`, `\n` (matches `CR`, `LF`, or `CRLF`), `%%`, `[[`, and `||`
  match literal characters. An unescaped `|` is an ignored field separator,
  matching `FORMAT`.
- On stream input, optional trailing `CR`/`LF`/`CRLF` is consumed at the end of
  each row.

`EXTRACTOR <module>:<function>` delegates field extraction to an external function
loaded from `<module>`, returning one field per call (of any supported scalar type)
until the end of a row or input.

<a name="clause_using"></a>

## Using clause

<pre>USING <a href="#clause_exprlist">&lt;expression list&gt;</a></pre>

As an alternative to the [expansion facility](#FGWEXPREF), SQL statements can use
placeholders as you would on an `OPEN` or `EXECUTE` statement. Use the `USING` clause to
list the expressions that should substitute placeholders. This feature can be used to
insert or update (should you ever get a working version of the `IFX_UPDDESC` feature)
text or byte values on the fly.

<a name="clause_conn"></a>

## Connection clause

<pre>CONNECTION [ DEFAULT [ SOURCE <a href="#clause_identifier">&lt;source name&gt;</a> ] | <a href="#clause_expr">&lt;expression&gt;</a> ]</pre>

SQL statements are normally executed against the current connection. The `CONNECTION`
clause allows to execute a single statement against a different connection, with the
only obvious restriction that it needs to be already established.

<a name="clause_aggregate"></a>

## Aggregate clause

<pre>AGGREGATE [ [ WHEN <a href="#clause_expr">&lt;boolean expression&gt;</a> THEN ] <a href="#clause_assignment">&lt;assignment clause&gt;</a> |
     WHEN <a href="#clause_expr">&lt;boolean expression&gt;</a> THEN [ BREAK | CONTINUE ] ] [,...]</pre>

Part of the `SELECT` and `INPUT` classes of statements, this is quite a flaxible clause,
in that it can be used to

- skip the initial or final part of an input stream (be it from a stored procedure a
  select, a file or a pipe), or individual records
- modify input records before they are stored
- calculate aggregates or maintain row counts
- redetermine target variables

Input field, both as part of expressions or in assignments, are denoted by
`COLUMN(`[`<expression>`](#clause_expr)`)`, with expression
denoting the field number.

<a name="clause_redir"></a>

## SQL redirection clause

<pre>[ &lt;insert statement&gt; [ <a href="#clause_conn">&lt;connection clause&gt;</a> ] |
  &lt;execute procedure statement&gt; [ <a href="#clause_conn">&lt;connection clause&gt;</a> ] |
  &lt;call statement&gt; [ <a href="#clause_conn">&lt;connection clause&gt;</a> ] |
  EXECUTE <a href="#clause_variable">&lt;variable&gt;</a> ]
[ <a href="#clause_using">&lt;using clause&gt;</a> ] [ AUTOCOMMIT <a href="#clause_expr">&lt;expression&gt;</a> ]</pre>

Besides storing data, or writing it in a formatted manner, data retrieval statements can
redirect it to a table, or can execute a stored procedure for each row retrieved.

There are a few limitations on the statements that can be executed:

- `INSERT` statements must have a `VALUES` clause
- `EXECUTE PROCEDURE` statements must not return any data
- Prepared statements can only be of the two types above
- The statements must have placeholders to match the fields/columns in the input data
  row

### Autocommit clause

`AUTOCOMMIT <expression>` commits redirected inserts in batches to avoid long
transactions. `<expression>` must evaluate to a positive integer `N`.

The target database commits every `N` rows, and commits any remaining partial batch
when all input rows have been processed. Behavior depends on the database source:
sources without transaction-batching support accept and ignore the clause, and
databases not currently in a transaction continue without error.

<a name="clause_storage"></a>

## Storage clause

<pre>INTO <a href="#clause_variable">&lt;variable&gt;</a> [<a href="#clause_cast">&lt;type cast&gt;</a>] [, <a href="#clause_variable">&lt;variable&gt;</a> [<a href="#clause_cast">&lt;type cast&gt;</a>]...]</pre>

Retrieved data can be stored locally. Use the `INTO` clause to list the target
variables.

<a name="clause_format"></a>

## Format clause

<pre>FORMAT [ BRIEF |
         [ FULL | VERTICAL ] [ <a href="#clause_expr">&lt;expression&gt;</a> ] [ HEADERS <a href="#clause_expr">&lt;expression&gt;</a> [, <a href="#clause_expr">&lt;expression&gt;</a>... ] ] |
         DELIMITED [<a href="#clause_expr">&lt;expression&gt;</a>] [ BY <a href="#clause_expr">&lt;expression&gt;</a> [ ESCAPE <a href="#clause_expr">&lt;expression&gt;</a> ] ] ]</pre>

Queries and display statements output can be formatted.

The `BRIEF` format only outputs column values separated by commas, with no formatting
whatsoever, `VERTICAL` will output rows in a header/column fashion (formatting columns
in the way), `DELIMITED` will produce a single line of delimited expressions (optionally
formatted as specified) and lastly `FULL` formats rows in a tabular fashion.

The first expression is a format specifier in which both c format specifiers and
[pictorial specifiers](#clause_picture) can be used. C formats are specified the usual
way (see `sprintf (3)`), while [pictorial](#clause_picture) formats have to be enclosed
in square brackets. Either way, format specifiers can be interspersed with plain text,
hard tabs and new lines, or `\n` and `\t`. To ease header formatting (in case plain text
appears in the format, in particular for vertical formats), columns can be separated
with the pipe (`|`) sign. This is not required though. Special characters (`[]%|` and
the quotes in use) can be escaped by doubling them. The backslash has special
significance only when followed by either 't' or 'n'.  
Note that there's no need to specify as many format specifiers as columns, while with
full format, more than needed will combine multiple rows into a single format.

The header clause specifies a list of headers to be output as the first row of the query
in full format, and preceding each column in vertical format. Headers will be padded to
the length of the appropriate field (full format) or the largest header (vertical).

As for formats, there's no need that the number of headers matches that of the items
being selected.

<a name="syntax_variations"></a>

## Syntax Variations

- `END [CLONE|WAIT|FOR|FOREACH|WHILE|IF|CASE]` can be replaced by `DONE`, `FI` and
  `ESAC` (a la bourne shell). Similarly `ELSE IF` can be replaced by `ELIF`.
- `errno`, `sqlcode`, `sqlerrd1` and `sqlerrd2` can be accessed directly rather than
  through `DBINFO`
- `CHARACTER_LENGTH` is a synonym for `CHAR_LENGTH`
- `SYSTEM` is a synonym for `RUN`
- several predefined functions, such as `RUN`, `EXEC`, `SPAWN`, `WAITPID` and `SLEEP`
  can be invodeked directly, rather than through `EXECUTE`, when the return value can be
  discarded, eg

  ```sql
  sleep 10;
  ```

  rather than

  ```sql
  EXECUTE sleep(10) RETURNING s;
  ```
- `==` and `!=` are synonyms for `=` and `<>` within [boolean expressions](#clause_expr)
- `COLUMN(`[`<expression>`](#clause_expr)`)` can be raplaced by
  `$`[`<expression>`](#clause_expr) (a la awk) within the
  [aggregate clause](#clause_aggregate)
- Similarly,
  `WHEN` [`<boolean expression>`](#clause_expr) `THEN` within
  the [aggregate clause](#clause_aggregate) can be replaced by
  `(`[`<boolean expression>`](#clause_expr)`)`. Be mindful that
  the [aggregate clause](#clause_aggregate) cannot mix and match the two syntax
  variations.
- `CAST(`[`<expression>`](#clause_expr)`, [INT[EGER]|FLOAT|DEC[IMAL]|MONEY|DATE|DATETIME [`[`<qualifier>`](#clause_qual)`]|INTERVAL [`[`<qualifier>`](#clause_qual)`]|STRING|BYTE])`
  is an alternative to the [cast operator](#clause_cast) anywhere within expressions

<a name="FGWEXPREF"></a>

## Expansion facility

The expansion facility caters for pick lists, query or application output substitution
anywhere in the script. Expansions are performed whenever a `<+ +>` pair is encountered,
can be freely nested and can be any of the following:

| Syntax | Description |
| --- | --- |
| `READ file [ file... ]` | displays the contents of multiple files |
| `EXEC pipe` | executes an arbitrary application |
| `GET` [`<expression>`](#clause_expr) `[,` [`<expression>`](#clause_expr)`... ]` | returns the concatenated results of the expression list |
| `PROMPT` [`<expression>`](#clause_expr) | opens a pop up window, prompts the evaluated [`<expression>`](#clause_expr) to the user, and returns the user response |
| `PASSWD` [`<expression>`](#clause_expr) | behaves like `PROMPT`, except that the text input by the user is not displayed |
| a `SELECT` statement | displays the results of a query. Queries are run against the current connection. |

prefix the above with any of the following options to change expansion behavior:

| Syntax | Description |
| --- | --- |
| `[ CODED \| LONE \| SILENT \| INCLUDE ]` | Specifies which expansion should be performed. `CODED` will open a code/description pick list (only the code is returned), `LONE` will open a description only pick list, `SILENT` will just do a plain expansion, while `INCLUDE` recursively includes the expansions found while processing the outer one. |
| `[ SINGLE \| MULTIPLE ]` | Specifies whether the expansion should return one or more values. For pick lists, this controls whether multiple selections are allowed. For silent expansions, whether only the first or all values should be returned. It does not apply to includes. |
| `PUT` [`<variable>`](#clause_variable) | Stores the output of the expansion in the variable specified. |
| `QUOTES` [`<expression>`](#clause_expr) | Specifies quotes to surround each value returned by get or multiple expansions. Default is none. Enter two characters to specify differring start and end quotes. |
| `SEPARATOR` [`<expression>`](#clause_expr) | Specifies the entry separator between each value returned by get or multiple expansions. Default is blank. |

A few gotchas:

- default behavior is `CODED SINGLE` (only because I use it a lot :-) wherever pick
  lists are allowed, and SILENT otherwise
- `QUOTES` and `SEPARATOR` are illegal with `SINGLE`, and imply `MULTIPLE` (so,
  `MULTIPLE` usage is redundant, with them)
- pick list expansions will fail if the pick list is empty, while `GET` and `SILENT`
  expansions can happily expand to nothing. this is useful to silently execute external
  applications
- The `PUT` clause can be source of unexpected side effects

Expansions can be commented using a `<* *>` pair. At par to `<+ +>` pairs, such comments
can be nested. Expansions and comment tokens can be escaped with a backslash. Note that
the backslash does not escape anything else, thus you don't need to escape it to use it
in the context of a select statement or a shell script.  
Finally, feel free to use whichever comment mechanism you like, as long as it makes
sense within the context in which it is used, eg `{}` or `--<CR>` in SQL statements, or
`#<CR>` in perl/awk/sh scripts.
