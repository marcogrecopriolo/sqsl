/*
	IPC.c  -  SQSL interpreter inter-process communication streams

	The 4glWorks application framework
	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Dec 26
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

#include "cosdc.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csqrc.h"
#include "crxuc.h"
#include "crqxd.h"
#include "cxslc.h"

#ifdef NT
#include <winsock2.h>
#include <ws2tcpip.h>
#define ipc_pid_t unsigned long
#define ipc_getpid GetCurrentProcessId
#else
#include <unistd.h>
#include <poll.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#define ipc_pid_t pid_t
#define ipc_getpid getpid
#endif

#define RC_NOSOCK    1
#define RC_NOPIPE    2
#define RC_NOBIND    3
#define RC_NOLISTEN  4
#define RC_NOACCEPT  5
#define RC_NOCONNECT 6
#define RC_BADFD     7
#define RC_BADADDR   8
#define RC_BADWSA    9
#define RC_NOSELECT  10

static char *messages[] = {
    "could not create ipc socket",
    "could not create ipc pipe",
    "ipc bind failed",
    "ipc listen failed",
    "ipc accept failed",
    "ipc connect failed",
    "invalid ipc descriptor",
    "invalid ipc address",
    "error initializing winsock",
    "ipc select failed"
};

#define IPC_LISTENER 1
#define IPC_PIPE     2
#define IPC_SOCK     3

#define IPC_ADDRLEN 128

typedef struct
{
    int fd_id;
    int os_fd;
    int kind;
    ipc_pid_t owner_pid;
    char addr[IPC_ADDRLEN];
} ipcentry_t;

static ipcentry_t *entries=NULL;
static int entry_count=0;
static int entry_cap=0;
static int rr_cursor=0;
static unsigned int auto_seq=0;

XSL_STATE

/*
**  initialize shared object
*/
DLLDECL int sqd_init(XSL_PARMS)
{
    XSL_SETSTATE
    return SO_MASK|SO_XPRFLG|SO_ABIANY;
}

static ipcentry_t *find_by_fdid(int fd_id)
{
    int i;

    for (i=0; i<entry_count; i++)
	if (entries[i].fd_id==fd_id)
	    return &entries[i];
    return NULL;
}

static ipcentry_t *find_by_osfd(int os_fd)
{
    int i;

    for (i=0; i<entry_count; i++)
	if (entries[i].os_fd==os_fd)
	    return &entries[i];
    return NULL;
}

static int add_entry(int fd_id, int os_fd, int kind, const char *addr)
{
    ipcentry_t *p;
    int cap;

    if (entry_count==entry_cap)
    {
	cap=entry_cap? entry_cap*2: 16;
	if (!(p=(ipcentry_t *) realloc(entries, cap*sizeof(ipcentry_t))))
	    return -1;
	entries=p;
	entry_cap=cap;
    }
    p=&entries[entry_count++];
    memset(p, 0, sizeof(ipcentry_t));
    p->fd_id=fd_id;
    p->os_fd=os_fd;
    p->kind=kind;
    p->owner_pid=ipc_getpid();
    if (addr)
    {
	strncpy(p->addr, addr, IPC_ADDRLEN-1);
	p->addr[IPC_ADDRLEN-1]='\0';
    }
    return 0;
}

static void remove_by_osfd(int os_fd)
{
    int i;

    for (i=0; i<entry_count; i++)
	if (entries[i].os_fd==os_fd)
	{
#ifndef NT
	    if (entries[i].kind==IPC_LISTENER && entries[i].addr[0] &&
		entries[i].owner_pid==ipc_getpid())
		unlink(entries[i].addr);
#endif
	    entries[i]=entries[--entry_count];
	    return;
	}
}

/*
**  low-level I/O callbacks
*/
static int ipc_close_os(int s)
{
    remove_by_osfd(s);
#ifdef NT
    return closesocket(s);
#else
    return close(s);
#endif
}

static ssize_t ipc_read_pipe(int s, void *b, int l)
{
    if (XSL_CALL(rxu_interrupted)())
    {
	errno=EINTR;
	return -1;
    }
#ifdef NT
    return recv(s, b, l, 0);
#else
    return read(s, b, l);
#endif
}

static ssize_t ipc_write_pipe(int s, void *b, int l)
{
#ifdef NT
    return send(s, b, l, 0);
#else
    return write(s, b, l);
#endif
}

static ssize_t ipc_read_sock(int s, void *b, int l)
{
    if (XSL_CALL(rxu_interrupted)())
    {
	errno=EINTR;
	return -1;
    }
    return recv(s, b, l, 0);
}

static ssize_t ipc_write_sock(int s, void *b, int l)
{
    return send(s, b, l, 0);
}

#ifdef NT
/*
**  create a full-duplex loopback TCP pair on Windows
*/
static int make_tcp_pair(int sv[2])
{
    WSADATA wsa;
    struct sockaddr_in addr;
    socklen_t alen=sizeof(addr);
    SOCKET lst=INVALID_SOCKET, s0=INVALID_SOCKET, s1=INVALID_SOCKET;
    int one=1;

    if (WSAStartup(MAKEWORD(2, 2), &wsa)!=0)
	return RC_BADWSA;
    if ((lst=socket(AF_INET, SOCK_STREAM, 0))==INVALID_SOCKET)
	goto bad;
    setsockopt(lst, SOL_SOCKET, SO_REUSEADDR, (const char *) &one, sizeof(one));
    memset(&addr, 0, sizeof(addr));
    addr.sin_family=AF_INET;
    addr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    addr.sin_port=0;
    if (bind(lst, (struct sockaddr *) &addr, sizeof(addr))!=0)
	goto bad;
    if (listen(lst, 1)!=0)
	goto bad;
    if (getsockname(lst, (struct sockaddr *) &addr, &alen)!=0)
	goto bad;
    if ((s0=socket(AF_INET, SOCK_STREAM, 0))==INVALID_SOCKET)
	goto bad;
    if (connect(s0, (struct sockaddr *) &addr, sizeof(addr))!=0)
	goto bad;
    if ((s1=accept(lst, NULL, NULL))==INVALID_SOCKET)
	goto bad;
    closesocket(lst);
    sv[0]=(int) s0;
    sv[1]=(int) s1;
    return 0;

bad:
    if (s1!=INVALID_SOCKET) closesocket(s1);
    if (s0!=INVALID_SOCKET) closesocket(s0);
    if (lst!=INVALID_SOCKET) closesocket(lst);
    WSACleanup();
    return RC_NOSOCK;
}
#endif

static int register_pair(int sv[2], int kind, int *id0, int *id1)
{
    ssize_t (*rf)(int, void *, int)=(kind==IPC_PIPE)? ipc_read_pipe: ipc_read_sock;
    ssize_t (*wf)(int, void *, int)=(kind==IPC_PIPE)? ipc_write_pipe: ipc_write_sock;

    if ((*id0=XSL_CALL(rxu_addfd)(sv[0], rf,
				  (kind==IPC_PIPE)? NULL: wf, ipc_close_os))==-1)
    {
#ifdef NT
	closesocket(sv[0]);
	closesocket(sv[1]);
#else
	close(sv[0]);
	close(sv[1]);
#endif
	return RC_BADFD;
    }
    if ((*id1=XSL_CALL(rxu_addfd)(sv[1], (kind==IPC_PIPE)? NULL: rf,
				  wf, ipc_close_os))==-1)
    {
#ifdef NT
	closesocket(sv[1]);
#else
	close(sv[1]);
#endif
	return RC_BADFD;
    }
    if (add_entry(*id0, sv[0], kind, NULL)<0 ||
	add_entry(*id1, sv[1], kind, NULL)<0)
	return RC_NOMEM;
    return 0;
}

/*
**  create a unidirectional pipe; returns (rfd, wfd)
**  usage: invoke ipc:mkpipe returning rfd, wfd;
*/
DLLDECL int mkpipe(fgw_stacktype *stk)
{
    exprstack_t o;
    int ac, rc, sv[2], id0, id1;

    XSL_CALL(rxu_arglist)(stk, &ac);
    memset(&o, 0, sizeof(o));
    if (ac!=0)
    {
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BFINV;
    }
#ifdef NT
    if ((rc=make_tcp_pair(sv))!=0)
#else
    if (pipe(sv)!=0)
    {
	rc=RC_NOPIPE;
#endif
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return rc;
#ifndef NT
    }
#endif
    if ((rc=register_pair(sv, IPC_PIPE, &id0, &id1))!=0)
    {
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return rc;
    }
    o.type=CINTTYPE;
    o.val.intvalue=id0;
    XSL_CALL(rxu_pushresult)(stk, &o);
    memset(&o, 0, sizeof(o));
    o.type=CINTTYPE;
    o.val.intvalue=id1;
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;
}

/*
**  create a full-duplex socket pair; returns (fd0, fd1)
**  usage: invoke ipc:pair returning fd0, fd1;
*/
DLLDECL int pair(fgw_stacktype *stk)
{
    exprstack_t o;
    int ac, rc, sv[2], id0, id1;

    XSL_CALL(rxu_arglist)(stk, &ac);
    memset(&o, 0, sizeof(o));
    if (ac!=0)
    {
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BFINV;
    }
#ifdef NT
    if ((rc=make_tcp_pair(sv))!=0)
#else
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv)!=0)
    {
	rc=RC_NOSOCK;
#endif
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return rc;
#ifndef NT
    }
#endif
    if ((rc=register_pair(sv, IPC_SOCK, &id0, &id1))!=0)
    {
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return rc;
    }
    o.type=CINTTYPE;
    o.val.intvalue=id0;
    XSL_CALL(rxu_pushresult)(stk, &o);
    memset(&o, 0, sizeof(o));
    o.type=CINTTYPE;
    o.val.intvalue=id1;
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;
}

/*
**  create a listener endpoint: ipc:listen_ipc([addr])
**  POSIX: AF_UNIX socket path (auto-generated in /tmp if omitted)
**  Windows: loopback TCP 127.0.0.1:0 (or specified port)
*/
DLLDECL int listen_ipc(fgw_stacktype *stk)
{
    exprstack_t *args, o;
    int ac, fd_id, rc=0;
    char addrbuf[IPC_ADDRLEN];
    char *errorinfo=XSL_CALL(rxu_errorinfo)();
#ifdef NT
    WSADATA wsa;
    struct sockaddr_in name;
    socklen_t namelen=sizeof(name);
    SOCKET sock=INVALID_SOCKET;
    int port=0, one=1, n=0;
#else
    struct sockaddr_un name;
    int sock=-1;
    char *path, pbuf[STRINGCONVSIZE];
    int n=0;
#endif

    args=XSL_CALL(rxu_arglist)(stk, &ac);
    memset(&o, 0, sizeof(o));
    if (ac>1)
    {
	rc=RC_BFINV;
	goto bad;
    }
#ifdef NT
    if (WSAStartup(MAKEWORD(2, 2), &wsa)!=0)
    {
	rc=RC_BADWSA;
	goto bad;
    }
    if (ac==1 && !XSL_CALL(rxu_isnull)(args))
    {
	port=XSL_CALL(rxu_toint)(args, &n);
	if (n || port<0 || port>65535)
	{
	    rc=RC_BADADDR;
	    goto bad;
	}
    }
    if ((sock=socket(AF_INET, SOCK_STREAM, 0))==INVALID_SOCKET)
    {
	rc=RC_NOSOCK;
	goto bad1;
    }
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (const char *) &one, sizeof(one));
    memset(&name, 0, sizeof(name));
    name.sin_family=AF_INET;
    name.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    name.sin_port=htons((u_short) port);
    if (bind(sock, (struct sockaddr *) &name, sizeof(name))!=0)
    {
	rc=RC_NOBIND;
	goto bad1;
    }
    if (listen(sock, 16)!=0)
    {
	rc=RC_NOLISTEN;
	goto bad1;
    }
    if (getsockname(sock, (struct sockaddr *) &name, &namelen)!=0)
    {
	rc=RC_NOBIND;
	goto bad1;
    }
    snprintf(addrbuf, sizeof(addrbuf), "127.0.0.1:%d", (int) ntohs(name.sin_port));
#else
    if (ac==1 && !XSL_CALL(rxu_isnull)(args))
    {
	path=XSL_CALL(rxu_tostring)(args, pbuf, &n);
	if (n || !path || !*path || strlen(path)>=sizeof(name.sun_path))
	{
	    rc=RC_BADADDR;
	    goto bad;
	}
	strncpy(addrbuf, path, sizeof(addrbuf)-1);
	addrbuf[sizeof(addrbuf)-1]='\0';
    }
    else
	snprintf(addrbuf, sizeof(addrbuf), "/tmp/sqsl-ipc-%ld-%u.sock",
		 (long) getpid(), ++auto_seq);
    if ((sock=socket(AF_UNIX, SOCK_STREAM, 0))==-1)
    {
	rc=RC_NOSOCK;
	goto bad1;
    }
    memset(&name, 0, sizeof(name));
    name.sun_family=AF_UNIX;
    strncpy(name.sun_path, addrbuf, sizeof(name.sun_path)-1);
    unlink(addrbuf);
    if (bind(sock, (struct sockaddr *) &name, sizeof(name))==-1)
    {
	rc=RC_NOBIND;
	goto bad1;
    }
    if (listen(sock, 16)==-1)
    {
	unlink(addrbuf);
	rc=RC_NOLISTEN;
	goto bad1;
    }
#endif
    if ((fd_id=XSL_CALL(rxu_addfd)((int) sock, NULL, NULL, ipc_close_os))==-1)
    {
#ifndef NT
	unlink(addrbuf);
	close(sock);
#else
	closesocket(sock);
#endif
	rc=RC_BADFD;
	goto bad;
    }
    if (add_entry(fd_id, (int) sock, IPC_LISTENER, addrbuf)<0)
    {
	ipc_close_os((int) sock);
	rc=RC_NOMEM;
	goto bad;
    }
    o.type=CINTTYPE;
    o.val.intvalue=fd_id;
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;

bad1:
#ifdef NT
    sprintf(errorinfo, "(%i)", WSAGetLastError());
    if (sock!=INVALID_SOCKET)
	closesocket(sock);
#else
    sprintf(errorinfo, "(%i)", errno);
    if (sock>=0)
	close(sock);
#endif
bad:
    XSL_CALL(rxu_setnull)(&o, CINTTYPE);
    XSL_CALL(rxu_pushresult)(stk, &o);
    return rc;
}

/*
**  return listener address string: ipc:addr(lfd)
*/
DLLDECL int addr(fgw_stacktype *stk)
{
    exprstack_t *args, o;
    ipcentry_t *e;
    int ac, fd_id, n=0;

    args=XSL_CALL(rxu_arglist)(stk, &ac);
    memset(&o, 0, sizeof(o));
    if (ac!=1)
    {
	XSL_CALL(rxu_setnull)(&o, CSTRINGTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BFINV;
    }
    fd_id=XSL_CALL(rxu_toint)(args, &n);
    if (n || !(e=find_by_fdid(fd_id)) || e->kind!=IPC_LISTENER)
    {
	XSL_CALL(rxu_setnull)(&o, CSTRINGTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BADFD;
    }
    o.type=CSTRINGTYPE;
    if (!(o.val.string=XSL_CALL(rxu_malloc)((int) strlen(e->addr)+1)))
    {
	XSL_CALL(rxu_setnull)(&o, CSTRINGTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_NOMEM;
    }
    strcpy(o.val.string, e->addr);
    o.length=(int) strlen(o.val.string);
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;
}

/*
**  accept incoming connection on listener: ipc:accept_ipc(lfd)
*/
DLLDECL int accept_ipc(fgw_stacktype *stk)
{
    exprstack_t *args, o;
    ipcentry_t *e;
    int ac, fd_id, n=0, csock, cfd_id;
    char *errorinfo=XSL_CALL(rxu_errorinfo)();

    args=XSL_CALL(rxu_arglist)(stk, &ac);
    memset(&o, 0, sizeof(o));
    if (ac!=1)
    {
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BFINV;
    }
    fd_id=XSL_CALL(rxu_toint)(args, &n);
    if (n || !(e=find_by_fdid(fd_id)) || e->kind!=IPC_LISTENER)
    {
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BADFD;
    }
    if (XSL_CALL(rxu_interrupted)())
    {
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_UINTR;
    }
    if ((csock=(int) accept(e->os_fd, NULL, NULL))==-1)
    {
#ifdef NT
	sprintf(errorinfo, "(%i)", WSAGetLastError());
#else
	if (errno==EINTR && XSL_CALL(rxu_interrupted)())
	{
	    XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	    XSL_CALL(rxu_pushresult)(stk, &o);
	    return RC_UINTR;
	}
	sprintf(errorinfo, "(%i)", errno);
#endif
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_NOACCEPT;
    }
    if ((cfd_id=XSL_CALL(rxu_addfd)(csock, ipc_read_sock, ipc_write_sock,
				    ipc_close_os))==-1)
    {
#ifdef NT
	closesocket(csock);
#else
	close(csock);
#endif
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BADFD;
    }
    if (add_entry(cfd_id, csock, IPC_SOCK, NULL)<0)
    {
	ipc_close_os(csock);
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_NOMEM;
    }
    o.type=CINTTYPE;
    o.val.intvalue=cfd_id;
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;
}

/*
**  connect to listener address: ipc:dial(addr)
*/
DLLDECL int dial(fgw_stacktype *stk)
{
    exprstack_t *args, o;
    int ac, n=0, cfd_id, rc=0;
    char *addr, abuf[STRINGCONVSIZE];
    char *errorinfo=XSL_CALL(rxu_errorinfo)();
#ifdef NT
    WSADATA wsa;
    struct sockaddr_in name;
    SOCKET sock=INVALID_SOCKET;
    char *colon, hostbuf[IPC_ADDRLEN];
    int port;
#else
    struct sockaddr_un name;
    int sock=-1;
#endif

    args=XSL_CALL(rxu_arglist)(stk, &ac);
    memset(&o, 0, sizeof(o));
    if (ac!=1)
    {
	rc=RC_BFINV;
	goto bad;
    }
    addr=XSL_CALL(rxu_tostring)(args, abuf, &n);
    if (n || !addr || !*addr)
    {
	rc=RC_BADADDR;
	goto bad;
    }
#ifdef NT
    if (WSAStartup(MAKEWORD(2, 2), &wsa)!=0)
    {
	rc=RC_BADWSA;
	goto bad;
    }
    strncpy(hostbuf, addr, sizeof(hostbuf)-1);
    hostbuf[sizeof(hostbuf)-1]='\0';
    if (!(colon=strrchr(hostbuf, ':')))
    {
	rc=RC_BADADDR;
	goto bad;
    }
    *colon='\0';
    port=atoi(colon+1);
    if (port<=0 || port>65535)
    {
	rc=RC_BADADDR;
	goto bad;
    }
    if ((sock=socket(AF_INET, SOCK_STREAM, 0))==INVALID_SOCKET)
    {
	rc=RC_NOSOCK;
	goto bad1;
    }
    memset(&name, 0, sizeof(name));
    name.sin_family=AF_INET;
    name.sin_addr.s_addr=inet_addr(hostbuf);
    name.sin_port=htons((u_short) port);
    if (connect(sock, (struct sockaddr *) &name, sizeof(name))!=0)
    {
	rc=RC_NOCONNECT;
	goto bad1;
    }
#else
    if (strlen(addr)>=sizeof(name.sun_path))
    {
	rc=RC_BADADDR;
	goto bad;
    }
    if ((sock=socket(AF_UNIX, SOCK_STREAM, 0))==-1)
    {
	rc=RC_NOSOCK;
	goto bad1;
    }
    memset(&name, 0, sizeof(name));
    name.sun_family=AF_UNIX;
    strncpy(name.sun_path, addr, sizeof(name.sun_path)-1);
    if (connect(sock, (struct sockaddr *) &name, sizeof(name))==-1)
    {
	rc=RC_NOCONNECT;
	goto bad1;
    }
#endif
    if ((cfd_id=XSL_CALL(rxu_addfd)((int) sock, ipc_read_sock, ipc_write_sock,
				    ipc_close_os))==-1)
    {
#ifdef NT
	closesocket(sock);
#else
	close(sock);
#endif
	rc=RC_BADFD;
	goto bad;
    }
    if (add_entry(cfd_id, (int) sock, IPC_SOCK, NULL)<0)
    {
	ipc_close_os((int) sock);
	rc=RC_NOMEM;
	goto bad;
    }
    o.type=CINTTYPE;
    o.val.intvalue=cfd_id;
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;

bad1:
#ifdef NT
    sprintf(errorinfo, "(%i)", WSAGetLastError());
    if (sock!=INVALID_SOCKET)
	closesocket(sock);
#else
    sprintf(errorinfo, "(%i)", errno);
    if (sock>=0)
	close(sock);
#endif
bad:
    XSL_CALL(rxu_setnull)(&o, CINTTYPE);
    XSL_CALL(rxu_pushresult)(stk, &o);
    return rc;
}

/*
**  multiplex read readiness across ipc descriptors:
**    ipc:wait_fd(timeout_ms, fd1 [, fd2 ...])
**  returns ready fd_id (>0), 0 on timeout, or null + error
**  skips null fd arguments (convenient with hash expansion fds.*)
*/
DLLDECL int wait_fd(fgw_stacktype *stk)
{
    exprstack_t *args, o;
    int ac, i, n=0, timeout, nfds=0, ready_id=0;
    int *fd_ids=NULL;
    ipcentry_t **ents=NULL;
    char *errorinfo=XSL_CALL(rxu_errorinfo)();
#ifdef NT
    fd_set rfds;
    struct timeval tv, *tvp=NULL;
    SOCKET maxsock=0;
    int rc;
#else
    struct pollfd *pfds=NULL;
    int rc;
#endif

    args=XSL_CALL(rxu_arglist)(stk, &ac);
    memset(&o, 0, sizeof(o));
    if (ac<1)
    {
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BFINV;
    }
    if (XSL_CALL(rxu_isnull)(&args[0]))
	timeout=-1;
    else
    {
	timeout=XSL_CALL(rxu_toint)(&args[0], &n);
	if (n)
	{
	    XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	    XSL_CALL(rxu_pushresult)(stk, &o);
	    return RC_BFINV;
	}
    }
    if (ac>1)
    {
	fd_ids=(int *) calloc(ac-1, sizeof(int));
	ents=(ipcentry_t **) calloc(ac-1, sizeof(ipcentry_t *));
	if (!fd_ids || !ents)
	{
	    free(fd_ids);
	    free(ents);
	    XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	    XSL_CALL(rxu_pushresult)(stk, &o);
	    return RC_NOMEM;
	}
	for (i=1; i<ac; i++)
	{
	    int fid;
	    ipcentry_t *e;

	    if (XSL_CALL(rxu_isnull)(&args[i]))
		continue;
	    fid=XSL_CALL(rxu_toint)(&args[i], &n);
	    if (n || !(e=find_by_fdid(fid)))
	    {
		free(fd_ids);
		free(ents);
		XSL_CALL(rxu_setnull)(&o, CINTTYPE);
		XSL_CALL(rxu_pushresult)(stk, &o);
		return RC_BADFD;
	    }
	    fd_ids[nfds]=fid;
	    ents[nfds]=e;
	    nfds++;
	}
    }
    if (nfds==0)
    {
	free(fd_ids);
	free(ents);
	o.type=CINTTYPE;
	o.val.intvalue=0;
	XSL_CALL(rxu_pushresult)(stk, &o);
	return 0;
    }

    /* Check buffered unread bytes in fgw_fdread() first (round-robin). */
    for (i=0; i<nfds; i++)
    {
	int idx=(rr_cursor+i)%nfds;

	if (ents[idx]->kind!=IPC_LISTENER && XSL_CALL(rxu_fdready)(fd_ids[idx]))
	{
	    ready_id=fd_ids[idx];
	    rr_cursor=(idx+1)%nfds;
	    goto done;
	}
    }
    if (XSL_CALL(rxu_interrupted)())
    {
	free(fd_ids);
	free(ents);
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_UINTR;
    }
#ifdef NT
    FD_ZERO(&rfds);
    for (i=0; i<nfds; i++)
    {
	SOCKET s=(SOCKET) ents[i]->os_fd;

	FD_SET(s, &rfds);
	if (s>maxsock)
	    maxsock=s;
    }
    if (timeout>=0)
    {
	tv.tv_sec=timeout/1000;
	tv.tv_usec=(timeout%1000)*1000;
	tvp=&tv;
    }
    rc=select((int) (maxsock+1), &rfds, NULL, NULL, tvp);
    if (rc==SOCKET_ERROR)
    {
	sprintf(errorinfo, "(%i)", WSAGetLastError());
	free(fd_ids);
	free(ents);
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_NOSELECT;
    }
    if (rc>0)
	for (i=0; i<nfds; i++)
	{
	    int idx=(rr_cursor+i)%nfds;

	    if (FD_ISSET((SOCKET) ents[idx]->os_fd, &rfds))
	    {
		ready_id=fd_ids[idx];
		rr_cursor=(idx+1)%nfds;
		break;
	    }
	}
#else
    if (!(pfds=(struct pollfd *) calloc(nfds, sizeof(struct pollfd))))
    {
	free(fd_ids);
	free(ents);
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_NOMEM;
    }
    for (i=0; i<nfds; i++)
    {
	pfds[i].fd=ents[i]->os_fd;
	pfds[i].events=POLLIN;
    }
    rc=poll(pfds, (nfds_t) nfds, timeout);
    if (rc<0)
    {
	if (errno==EINTR && XSL_CALL(rxu_interrupted)())
	{
	    free(pfds);
	    free(fd_ids);
	    free(ents);
	    XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	    XSL_CALL(rxu_pushresult)(stk, &o);
	    return RC_UINTR;
	}
	sprintf(errorinfo, "(%i)", errno);
	free(pfds);
	free(fd_ids);
	free(ents);
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_NOSELECT;
    }
    if (rc>0)
	for (i=0; i<nfds; i++)
	{
	    int idx=(rr_cursor+i)%nfds;

	    if (pfds[idx].revents & (POLLIN|POLLHUP|POLLERR|POLLNVAL))
	    {
		ready_id=fd_ids[idx];
		rr_cursor=(idx+1)%nfds;
		break;
	    }
	}
    free(pfds);
#endif
done:
    free(fd_ids);
    free(ents);
    o.type=CINTTYPE;
    o.val.intvalue=ready_id;
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;
}

/*
**  returns error message
*/
DLLDECL void sqd_errmsg(int err, char *buf, int len)
{
    size_t cur, avail;

    if (!buf || len<=0 || err<1 || err>(int)(sizeof(messages)/sizeof(messages[0])))
	return;
    cur=strlen(buf);
    if (cur+1>=(size_t) len)
	return;
    avail=(size_t) len-cur-1;
    strncat(buf, messages[err-1], avail);
}
