# Structured Query Scripting Language demo scripts

Several scripts are provided in the doc directory that demonstrate some of the
structured query scripting language capabilities.

[database.sqsl](#database), [tables.sqsl](#tables), [columns.sqsl](#columns),
[index.sqsl](#index) and [users.sqsl](#users) provide dbaccess or onmonitor like reports
listing, unsurprisingly, all the databases in an instance, all the tables in a database
(choosen through a drop down list), all the columns or indexes in a table (selected
through two drop down lists...) and all the users and related rights in a database.

[workload1.sqsl](#workload1) and [workload2.sqsl](#workload2) demonstrate ways to
quickly set up multiple processes all connecting to a single database and generating sql
load. The first script uses a hash of prepared statements, while the second uses the
expansion facility.

[migrate.sqsl](#migrate) demontrates parallel data transfer across two engines using
output redirection.

[httpd.sqsl](#httpd) demonstrates a daemonising pre-forking HTTP/1.1 server built on the `net`
stream library.

[ipcagg.sqsl](#ipcagg) demonstrates parallel worker aggregation using the `ipc`
stream library (`ipc:mkpipe`, `ipc:listen_ipc`, `ipc:wait_fd`).

All scripts are fully functional, with the exception of migrate.sqsl which requires
specifying a few items like source and target instance, database and tables before it
can be used.

<a name="database"></a>

## database.sqsl

```sql
database sysmaster;
select name, owner, created, partnum, case
  when (is_buff_log=1) then 'B'
  when (is_ansi=1) then 'A'
  when (is_logging=1) then 'U'
  else 'N' end
  from sysdatabases
  format full "%-20s %-20s [ddd, dd mmm yyyy] |0x%08x |   %-4s"
  headers "Database", "Owner", "Date created", "Systables", "Status
";
close database
```

<a name="tables"></a>

## tables.sqsl

```sql
database sysmaster;
database <+lone select name from sysdatabases+>;
select tabname, tabid, partnum, owner, created, nrows, case
  when (tabtype="V") then 'View'
  when (tabtype=" " or tabtype is null) then 'GLS/ver'
  when (tabtype="S") then 'Synonym'
  when (partnum=0) then 'Fragmented'
  else 'Plain' end
  from systables
order by tabid
  format full "%-18s %5i |0x%08x %8s [ddd, dd mmm yyyy] %8i %-7.7s"
    headers "Name", "Tabid", "Partnum", "Owner", "Created", "Rows", "Type
     ";
close database
```

<a name="columns"></a>

## columns.sqsl

```sql
database sysmaster;
database <+lone select name from sysdatabases+>;
select colname, colno, decode(mod(coltype, 256),
  0, 'Char', 1, 'Smallint', 2, 'Integer', 3, 'Float', 4, 'Smallfloat',
  5, 'Decimal', 6, 'Serial', 7, 'Date', 8, 'Money', 10, 'Datetime',
  11, 'Byte', 12, 'Text', 13, 'Varchar', 14, 'Interval',
  'Unknown'), decode(mod(coltype, 256),
  0, collength||'', 5, round(collength/256,0) || '.' || mod(coltype, 256),
  8, round(collength/256,0) || '.' || mod(collength, 256),
  13, mod(collength, 256) || ',' || round(collength/256, 0), ''), case
  when (coltype>255) then 'No'
  else 'Yes' end
  from syscolumns
  where tabid=<+coded select tabid, tabname from systables order by tabid+>
  order by colno
  format full "%-18s| |%-16s %-7s %-6s"
    headers "Name", "", "Type", "Length", "Nulls
     ";
close database
```

<a name="index"></a>

## index.sqsl

```sql
database sysmaster;
database <+lone select name from sysdatabases+>;
display  "Name", "Owner", "Type", "Cluster", "Column"
  format full "%-18s %-8s %-7s %-7s %-18s";
foreach select idxname, owner, idxtype, clustered, colname, part2, part3,
               part4, part5, part6, part7, part8
  from sysindexes i, syscolumns c
  where i.tabid=<+coded put tbl select tabid, tabname
   from systables order by tabid+>
    and c.tabid=i.tabid
    and i.part1=c.colno
  order by idxname
  into name, owner, type, clustered, col1, part2, part3, part4, part5,
       part6, part7, part8;
    display name, owner, type, clustered, col1
      format full "%-18s %-8s %3s     %3s     %-18s";
    for col in part2, part3, part4, part5, part6, part7, part8;
	if (length(col)=0);
	    break;
	fi;
	select colname from syscolumns c
	  where c.colno=?
	    and c.tabid=?
	  using col, tbl
	  format full "\t\t\t\t\t    %-18s";
    done;
    display "";
done;
close database
```

<a name="users"></a>

## users.sqsl

```sql
database sysmaster;
database <+lone select name from sysdatabases+>;
select username,  case
  when (usertype="D") then 'DBA'
  when (usertype="R") then 'Resource'
  else 'Normal' end
  from sysusers
  order by username
  format full "%-8s %-10s"
    headers "Name", "Type
     ";
close database
```

<a name="workload1"></a>

## workload1.sqsl

```sql
{ initialize some vars - alter as you see fit }
let maxproc=10;
let db="sysmaster";
let u="";
let pwd="<*passwd "enter the password, here"*>";

{ control file to flag that children can bash the engine }
output to "/tmp/childend";
display "0" format delimited;
append to default;

{ fork the children }
clone maxproc into i, p(i);

    { connect, discard errors and output }
    whenever error continue;
    output to "/dev/null";
    connect to db <+get case when (length(u)>0) then "user u using pwd" end+>;

    { prepare some statements, I really ought to refine this }
    for s in 0 to 9;
	create temp table t<+get s+>(col1 int);
	prepare st(s) from insert into t<+get s+> values(?) using random(1000);
	prepare st(s+10) from update t<+get s+> set col1=col1-1
	  where col1=?
	  using random(1000);
	prepare st(s+20) from delete from t<+get s+>
	  where col1=?
	  using random(1000);
	prepare st(s+30) from select * from t<+get s+>;
    done;

    { continually execute statements checking if we have to quit }
    while (1);
	input from "/tmp/childend" pattern delimited into childend;
	if (childend);
	    exit 1;
	fi;
        execute (st(random(40)));
    done;

  { the parent just amorously keeps track of the children }
  parent;
    if (p(i)<0);
	append to "/tmp/childstatus";
	display "child ", i, " error ", dbinfo("errno");
	break;
    fi;
done;

{ wait for user to have had enough }
--<+prompt "just say when to stop"+>

{ change the control file and wait for the offsprings to go away }
output to "/tmp/childend";
display "1" format delimited;
let i=0;
wait for p.* into r, d;
done;
```

<a name="workload2"></a>

## workload2.sqsl

```sql
{ initialize some vars - alter as you see fit }
let maxproc=10;
let db="sysmaster";
let u="";
let pwd="<*passwd "enter the password, here"*>";

{ control file to flag that children can bash the engine }
output to "/tmp/childend";
display "0" format delimited;
append to default;

{ define some statements }
for s in 0 to 9;
    let st(s)="create temp table t<+get s+>(col1 int)";
    let st(s+10)="insert into t<+get s+> values(?) using random(1000)";
    let st(s+20)="update t<+get s+> set col1=col1-1 where col1=? using random(1000)";
    let st(s+30)="delete from t<+get s+> where col1=? using random(1000)";
    let st(s+40)="select * from t<+get s+>";
    let st(s+50)="drop table t<+get s+>";
done;

<* this is functionally equivalent to the above, although sligthly more
   advanced
let st(0)="create temp table t\<+get random(9)\+>(col1 int)";
let st(1)="insert into t\<+get random(9)+\> values(?) using random(1000)";
let st(2)="update t\<+get random(9)+\> set col1=col1-1 where col1=? using random(1000)";
let st(3)="delete from t\<+get random(9)\+> where col1=? using random(1000)";
let st(4)="select * from t\<+get random(9)\+>";
let st(5)="drop table t\<+get random(9)\+>"; *>

{ fork the children }
clone maxproc into i, p(i);

    { connect, discard errors and output }
    whenever error continue;
    output to "/dev/null";
    connect to db <+get case when (length(u)>0) then "user u using pwd" end+>;

    { continually execute statements checking if we have to quit }
    while (1);
	input from "/tmp/childend" pattern delimited into childend;
	if (childend);
	    exit 1;
	fi;
	<*get st(random(6))*>
        <+get st(random(60))+>;
    done;

  { the parent just amorously keeps track of the children }
  parent;
    if (p(i)<0);
	append to "/tmp/childstatus";
	display "child ", i, " error ", dbinfo("errno");
	break;
    fi;
done;

{ wait for user to have had enough }
--<+prompt "just say when to stop"+>

{ change the control file and wait for the offsprings to go away }
output to "/tmp/childend";
display "1" format delimited;
wait for p.* into r, d;
done;
```

<a name="migrate"></a>

## migrate.sqsl

```sql
{ initialize some vars }
let maxproc=10;
let dstdb="informix@rules";
let srcdb="db2maybe";
let srcu="";
let srcpwd="<*passwd "enter the source db password, here"*>";
let dstu="";
let dstpwd="<*passwd "enter the dest db password, here"*>";
let maxtab=0;

{ load source and dest table names }
foreach read from "/tmp/migratetab" pattern delimited
  into src(maxtab), dst(maxtab), cols(maxtab);
    let maxtab=maxtab+1;
done;
if (maxproc>maxtab);
    let maxproc=maxtab;
fi;

{ while we have tables and have fired enough children,
  assign a child to a table }
let i=0;
let t=0;
while (t<maxtab);
    while (i<maxproc);
	let p=fork;

	{ the child connects and moves data }
	if (p=0);
	    whenever error continue;
	    output to "/dev/null";
	    connect to srcdb <+get case when (length(srcu)>0)
					then "user srcu using srcpwd" end+>
		source db2sqc;
	    connect to dstdb <+get case when (length(dstu)>0)
					then "user dstu using dstpwd" end+>
		source ifmx;
	    let c=1;
	    let collist="?";
	    while (c<cols(t));
		let collist=collist||", ?";
		let c=c+1;
	    done;
	    select * from <+get src(t)+> connection srcdb
		insert into <+get dst(t)+> values (<+get collist+>)
		    connection dstdb;
	    if (dbinfo("sqlca.sqlerrd2"));
		exit 1;
	    else;
		exit 0;
	    fi;

	{ the parent just adds the child and table to the child list,
	  and skips to next  }
	elif (p<0);
	    display "child ", i, " error ", dbinfo("errno");

	    { ought to exit here, but we'll carry on }

	else;
	    let tb(p)=t;
	    let i=i+1;
	    let t=t+1;
	fi;
    done;

    { when child list full, just wait for one to finish,
      before spawning another }
    let p=wait;
    if (dbinfo("$?"));
	display "migration of ", src(tb(p)), " to ", dst(tb(p)), " failed";
    fi;
    let i=i-1;
done;

{ and finally just wait for the remaining children }
while (i);
    let p=wait;
    if (dbinfo("$?"));
	display "migration of ", src(tb(p)), " to ", dst(tb(p)), " failed";
    fi;
    let i=i-1;
done
```

<a name="httpd"></a>

## httpd.sqsl

A small daemonising pre-forking HTTP/1.1 server using `net:listen_sock`,
`net:port`, and `net:accept_sock`. On startup it prints the listening URL, its
daemon PID, and the log file path, writes the PID to the log, and logs each
handled request. Stop it with `kill -INT <pid>` or `kill -TERM <pid>`
(which stops and reaps all workers).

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

<a name="ipcagg"></a>

## ipcagg.sqsl

Demonstrates two parallel fan-in patterns using the `ipc` stream library:

1. A shared `invoke ipc:mkpipe returning rfd, wfd;` across `CLONE` workers, where the
   parent collects partial min/max/sum/count aggregates as each worker finishes.
2. A local `ipc:listen_ipc` / `ipc:addr()` / `ipc:dial()` / `ipc:accept_ipc()`
   listener multiplexed with `ipc:wait_fd()`, reading multiple messages per
   worker without blocking on any single child.

Environment variables (optional):

- `SQSL_IPC_WORKERS`: number of worker processes (default `4`)
