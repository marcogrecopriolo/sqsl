# Structured Query Scripting Language demo scripts

Several scripts are provided in the `demo` directory that demonstrate some of the
structured query scripting language capabilities. All scripts are ready to run
without editing, though some expect environment variables, interactive prompts,
or a specific database engine as noted below.

- [Informix](#informix)
- [Postgres](#postgres)
- [Migration](#migration)
- [Workload](#workload)
- [Web server](#web-server)
- [Various](#various)

<a name="informix"></a>

## Informix

The scripts under `demo/informix/` target Informix (`sysmaster` / system
catalogs) and provide `dbaccess`- or `onmonitor`-like reports listing all the
databases in an instance, all the tables in a database (chosen through a drop
down list), all the columns or indexes in a table (selected through two drop
down lists), and all the users and related rights in a database, plus an
`UPDATE STATISTICS` generator and runner modeled after Art Kagel's `dostats`.

### [database.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/informix/database.sqsl)

Connects to `sysmaster` and lists all databases from `sysdatabases` with owner,
creation date, `partnum`, and logging status (`B` buffered, `A` ANSI, `U`
unbuffered, `N` none).

### [tables.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/informix/tables.sqsl)

Connects to `sysmaster`, prompts for a database with `<+lone ...+>`, and lists
tables from `systables` ordered by `tabid` with `partnum`, owner, creation date,
row count, and type (`View`, `GLS/ver`, `Synonym`, `Fragmented`, or `Plain`).

### [columns.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/informix/columns.sqsl)

Prompts for a database and table (`<+lone ...+>` / `<+coded ...+>`), then lists
columns from `syscolumns` with decoded data type, length/precision, and
nullability.

### [indexes.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/informix/indexes.sqsl)

Prompts for a database and table, then lists indexes from `sysindexes` with
owner, type, clustering flag, and all key columns (`part1`–`part8`).

### [users.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/informix/users.sqsl)

Prompts for a database and lists users from `sysusers` with their privilege
level (`DBA`, `Resource`, or `Normal`).

### [dostats.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/informix/dostats.sqsl)

A port of Art Kagel's `dostats` and `drive_dostats` (`utils2_ak`) using
`getopt()` for command-line flags, nested `<+silent separator ", " select ...+>`
expansions to build column lists, and optional parallel execution via `CLONE`
and `ipc:mkpipe` (requires the `ipc` stream library for `-j > 1`).

- Selection and filtering: `-d <dbpat>` (`MATCHES` via `sysmaster`), `-h <host>`,
  `-t <tblpat>`, repeatable `-i`/`-x <tbl|@file>`, and `-p` (stored procedures
  only when no `-t`/`-i` is given)
- Distribution policy: `LOW` per table; `HIGH` on all non-blob columns for
  small tables (`<= -b`, default `1000`); otherwise `HIGH` on distinct leading
  index keys (`abs(part1)` for `DESC`) and `MEDIUM` on remaining non-blob
  columns; skips `BYTE`/`TEXT`
- Tuning: `-D` (`DISTRIBUTIONS ONLY`), `-r` (`HIGH` resolution, default `0.5`),
  `-m` (`MEDIUM` resolution, default `2.5`), `-c` (`MEDIUM` confidence, default
  `0.95`), `-Q` (table `PDQPRIORITY`, default `50`), `-P` (procedure
  `PDQPRIORITY`, default `0`), and `-w` (`SET LOCK MODE TO WAIT`)
- Execution: `-f <file>` / `-n` (dry-run to file or stdout), `-j <nprocs>`
  (snake-draft balanced workers, `-a` for smallest-first), `-E` (continue on
  SQL errors), `-q` (quiet), `-v` (verbose), and `-H` (help)

```bash
./cli -- ../demo/informix/dostats.sqsl -d mydb -n
./cli -- ../demo/informix/dostats.sqsl -d "app*" -D -Q 50 -j 4
./cli -- ../demo/informix/dostats.sqsl -d mydb -t "cust*" -f /tmp/stats.sql
./cli -- ../demo/informix/dostats.sqsl -d mydb -p -P 0
```

<a name="postgres"></a>

## Postgres

The scripts under `demo/postgres/` target PostgreSQL (`pg_catalog`) and
provide equivalent catalog reports, plus a live session monitor backed by
`pg_stat_activity`.

### [databases.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/postgres/databases.sqsl)

Lists all databases from `pg_database` with owner, encoding, template and
connection flags, and size (showing `n/a` when the current role lacks `CONNECT`
privilege).

### [tables.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/postgres/tables.sqsl)

Connects to `postgres`, prompts for a database with `<+lone ...+>`, and lists
user tables, views, materialized views, partitioned tables, sequences, and
foreign tables with owner, estimated rows, and total on-disk size.

### [columns.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/postgres/columns.sqsl)

Prompts for a database and relation (`schema.name`), then lists column
positions, names, formatted SQL types, nullability, and default expressions.

### [indexes.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/postgres/indexes.sqsl)

Prompts for a database and relation (`schema.name`), then lists each index's
access method, key constraint (`PK`/`UQ`), clustered and valid flags, size, and
full `pg_get_indexdef()` definition.

### [roles.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/postgres/roles.sqsl)

Lists roles from `pg_roles` along with `SUPERUSER`, `CREATEDB`, `CREATEROLE`,
`LOGIN`, and connection limit settings.

### [activity.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/postgres/activity.sqsl)

Shows active sessions from `pg_stat_activity` (excluding the script's own
backend): PID, database, user, state, wait event, query duration, client
address, and single-line query preview.

<a name="migration"></a>

## Migration

Parallel data transfer across two SQL engines using `fork()`, `wait()`, and
output redirection. Requires source/destination environment variables and a
table list file before running.

### [migrate.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/migrate.sqsl)

Copies tables in parallel across two SQL sources using `SELECT ... INSERT ...`
redirection with explicit `"src"`/`"dst"` connection aliases.

Requires `SQSL_SRC_SOURCE`, `SQSL_SRC_CONN`, `SQSL_DST_SOURCE`, and
`SQSL_DST_CONN`. User names and passwords are requested interactively via
`<+prompt ...+>` / `<+passwd ...+>` (leave user name blank to use default
credentials). Optional variables:

- `SQSL_MIGRATE_FILE`: table list file, delimited as `src|dst|cols|` (default `/tmp/migratetab`)
- `SQSL_MIGRATE_WORKERS`: max concurrent workers (default `10`)

<a name="workload"></a>

## Workload

Multi-process SQL load generators that connect to any supported SQL source and
keep worker processes busy until `/tmp/childend` flips from `0` to `1`. The
first uses a hash of prepared statements, while the second uses the expansion
facility.

### [workload1.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/workload1.sqsl)

Spawns 10 `CLONE` workers that create temp tables `t0`–`t9`, store 40 prepared
`INSERT`/`UPDATE`/`DELETE`/`SELECT` statements in a hash, and run random
prepared statements until `/tmp/childend` flips from `0` to `1`.

Requires `SQSL_SOURCE` (`ifmx`, `postgres`, `mysql`, `solid`, `db2cli`, or
`db2sqc`) and `SQSL_CONN`; user name and password are requested interactively
via `<+prompt ...+>` / `<+passwd ...+>` (leave user name blank to use default
credentials). Selects temp table syntax per source (`create temp table` for
Informix/PostgreSQL, `create temporary table` for MySQL/solidDB,
`declare global temporary table session.* not logged` for DB2).

### [workload2.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/workload2.sqsl)

Same environment variables, interactive `<+prompt ...+>` / `<+passwd ...+>`
expansions, and per-source temp table syntax as `workload1.sqsl`, but stores
60 SQL strings (`CREATE`, `INSERT`, `UPDATE`, `DELETE`, `SELECT`, `DROP`) in a
hash and executes random ones via dynamic `<+get ...+>` expansion instead of
`PREPARE`/`EXECUTE`.

<a name="web-server"></a>

## Web server

A daemonising pre-forking HTTP/1.1 server built on the `net` stream library.

### [httpd.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/httpd.sqsl)

Uses `net:listen_sock`, `net:port`, and `net:accept_sock`. On startup it prints
the listening URL, its daemon PID, and the log file path, writes the PID to the
log, and logs each handled request. Stop it with `kill -INT <pid>` or
`kill -TERM <pid>` (which stops and reaps all workers).

Note: `httpd.sqsl` is meant to be run from the command line using `cli`, as
it daemonises itself. Running it from the command line with `i4gldemo` should
still work, but running it interactively from any client is untested and may
lead to unexpected behaviour.

Environment variables (all optional):

- `SQSL_HTTP_HOST`: bind address (default `127.0.0.1`)
- `SQSL_HTTP_PORT`: listen port (default `8080`, `0` chooses an ephemeral port)
- `SQSL_HTTP_ROOT`: directory for static files (default `.`)
- `SQSL_HTTP_WORKERS`: number of worker processes (default `4`)
- `SQSL_HTTP_LOG`: log file path (default `/tmp/sqsl-httpd.log`)

Built-in routes:

- `/`: HTML landing page with server info rendered via `output format html` / `output width null`
- `/time`: plain text current timestamp
- `/status`: JSON status object
- `/headers`: HTML page echoing the request line and headers via `output format html` / `output width 0`
- other `GET`/`HEAD` paths: serves files under `SQSL_HTTP_ROOT` (rejecting `..`)

<a name="various"></a>

## Various

Additional standalone demos showcasing the `ipc` stream library, `PATTERN`
parsing, and recent SQSL syntax additions.

### [ipcagg.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/ipcagg.sqsl)

Demonstrates two parallel fan-in patterns using the `ipc` stream library:

1. A shared `execute ipc:mkpipe returning rfd, wfd;` across `CLONE` workers, where the
   parent collects partial min/max/sum/count aggregates as each worker finishes.
2. A local `ipc:listen_ipc` / `ipc:addr()` / `ipc:dial()` / `ipc:accept_ipc()`
   listener multiplexed with `ipc:wait_fd()`, reading multiple messages per
   worker without blocking on any single child.

Environment variables (optional):

- `SQSL_IPC_WORKERS`: number of worker processes (default `4`)

### [logreport.sqsl](https://github.com/marcogrecopriolo/sqsl/blob/master/demo/logreport.sqsl)

Parses request logs generated by `httpd.sqsl` using a `PATTERN` expression
(`"[%Y-%m-%d %H:%M:%S] [[%d] %s %s -> %d"`), skips non-matching lines such as
the startup banner, and summarizes requests by status code, path, and worker
PID. Also demonstrates multi-assign `LET`, backtick-quoted identifiers,
empty `()` on zero-argument calls, and `;`-less `THEN`/`ELSE`/`DO`.

Environment variables (optional):

- `SQSL_LOG_FILE`: log file to analyze (if unset, generates and analyzes a
  sample log at `/tmp/sqsl-logreport.sample`)
