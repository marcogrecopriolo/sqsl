/*
	socket.c  -  SQSL interpreter socket data streams

	The 4glWorks application framework
	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Jun 16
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
#include "errno.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "csqrc.h"
#include "crxuc.h"
#include "crqxd.h"
#include "cxslc.h"

#ifdef NT
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#endif

#define RC_BADIP     1
#define RC_BADPORT   2
#define RC_NOSOCK    3
#define RC_NOCONNECT 4
#define RC_BADFD     5
#define RC_BADWSA    6
#define RC_NOBIND    7
#define RC_NOLISTEN  8
#define RC_NOACCEPT  9

static char *messages[] = {
    "invalid ip address or host name",
    "invalid port or service name",
    "could not obtain socket",
    "connection failed",
    "unable to add file descriptor",
    "error initializing winsock",
    "bind failed",
    "listen failed",
    "accept failed"
};

typedef struct
{
    int fd_id;
    int sock;
    int port;
} listener_t;

static listener_t *listeners=NULL;
static int listener_count=0;
static int listener_cap=0;

XSL_STATE

/*
**  initialize shared object
*/
DLLDECL int sqd_init(XSL_PARMS)
{
    XSL_SETSTATE
    return SO_MASK|SO_XPRFLG|SO_ABIANY;
}

/*
**  read routine passed to fd_read
*/
static ssize_t sokread(int s, void *b, int l)
{
    if (XSL_CALL(rxu_interrupted)())
    {
	errno=EINTR;
	return -1;
    }
    return recv(s, b, l, 0);
}

/*
**  write routine passed to fd_write
*/
static ssize_t sokwrite(int s, void *b, int l)
{
    return send(s, b, l, 0);
}

/*
**  close routine passed to fd_close
*/
static int sokclose(int s)
{
#ifdef NT
    return closesocket(s);
#else
    return close(s);
#endif
}

static int resolve_host(exprstack_t *host, struct sockaddr_in *name)
{
    struct hostent *hostrec;

    if (host->type!=CSTRINGTYPE || XSL_CALL(rxu_isnull)(host))
	return RC_BADIP;
    if ((hostrec=gethostbyname(host->val.string))!=NULL)
    {
	name->sin_family=hostrec->h_addrtype;
	XSL_CALL(fgw_move)((char *) &name->sin_addr, (char *) hostrec->h_addr,
			   hostrec->h_length);
	return 0;
    }
    {
	unsigned long addr=inet_addr(host->val.string);

	if (addr==INADDR_NONE)
	    return RC_BADIP;
	name->sin_family=AF_INET;
	name->sin_addr.s_addr=addr;
	return 0;
    }
}

static int resolve_port(exprstack_t *port, int allow_zero, unsigned short *out)
{
    struct servent *servrec;
    int p, n=0;

    if (XSL_CALL(rxu_isnull)(port) || (port->type!=CINTTYPE && port->type!=CSTRINGTYPE))
	return RC_BADPORT;
    if (port->type==CSTRINGTYPE && (servrec=getservbyname(port->val.string, "tcp"))!=NULL)
    {
	*out=servrec->s_port;
	return 0;
    }
    p=XSL_CALL(rxu_toint)(port, &n);
    if (n || p<(allow_zero? 0: 1) || p>65535)
	return RC_BADPORT;
    *out=htons((unsigned short) p);
    return 0;
}

static int add_listener(int fd_id, int sock, int port)
{
    if (listener_count==listener_cap)
    {
	int newcap=listener_cap? listener_cap*2: 4;
	listener_t *tmp=(listener_t *) realloc(listeners, (size_t) newcap*sizeof(listener_t));

	if (!tmp)
	    return -1;
	listeners=tmp;
	listener_cap=newcap;
    }
    listeners[listener_count].fd_id=fd_id;
    listeners[listener_count].sock=sock;
    listeners[listener_count].port=port;
    listener_count++;
    return 0;
}

static listener_t *find_listener(int fd_id)
{
    int i;

    for (i=0; i<listener_count; i++)
	if (listeners[i].fd_id==fd_id)
	    return &listeners[i];
    return NULL;
}

DLLDECL int tcp(fgw_stacktype *stk)
{
    exprstack_t *host, *port, o;
    int ac, rc=0;
    struct sockaddr_in name;
    int sock;
    int fd_id;
    char *errorinfo=XSL_CALL(rxu_errorinfo)();
#ifdef NT
    WSADATA wsa;
#endif

    host=XSL_CALL(rxu_arglist)(stk, &ac);
    memset(&o, 0, sizeof(o));

    /* need 2 parameters */
    if (ac!=2)
    {
	rc=RC_BFINV;
	goto exit;
    }
    port=host+1;

#ifdef NT
    if (WSAStartup(MAKEWORD(2,2), &wsa)!=0)
    {
	rc=RC_BADWSA;
	goto exit;
    }
#endif

    memset(&name, 0, sizeof(name));
    if ((rc=resolve_host(host, &name))!=0)
	goto exit;
    if ((rc=resolve_port(port, 0, &name.sin_port))!=0)
	goto exit;
    if ((sock=socket(AF_INET, SOCK_STREAM, 0))==-1)
    {
	rc=RC_NOSOCK;
	goto exit1;
    }
    if (connect(sock, (struct sockaddr *) &name, sizeof(name))==-1)
    {
	sokclose(sock);
	rc=RC_NOCONNECT;
	goto exit1;
    }
    if ((fd_id=XSL_CALL(rxu_addfd)(sock, sokread, sokwrite, sokclose))==-1)
    {
	sokclose(sock);
	rc=RC_BADFD;
	goto exit;
    }

    o.type=CINTTYPE;
    o.val.intvalue=fd_id;
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;

exit1:
#ifdef NT
    sprintf(errorinfo, "(%i)", WSAGetLastError());
#else
    sprintf(errorinfo, "(%i)", errno);
#endif

exit:

#ifdef NT
    WSACleanup();
#endif
    XSL_CALL(rxu_setnull)(&o, CSTRINGTYPE);
    XSL_CALL(rxu_pushresult)(stk, &o);
    return rc;
}

/*
**  bind and listen on a TCP socket: net:listen([host,] port)
*/
DLLDECL int listen_sock(fgw_stacktype *stk)
{
    exprstack_t *args, *port, o;
    int ac, rc=0, one=1;
    struct sockaddr_in name;
    socklen_t namelen=sizeof(name);
    int sock=-1, fd_id;
    char *errorinfo=XSL_CALL(rxu_errorinfo)();
#ifdef NT
    WSADATA wsa;
#endif

    args=XSL_CALL(rxu_arglist)(stk, &ac);
    memset(&o, 0, sizeof(o));
    if (ac!=1 && ac!=2)
    {
	rc=RC_BFINV;
	goto exit;
    }

#ifdef NT
    if (WSAStartup(MAKEWORD(2,2), &wsa)!=0)
    {
	rc=RC_BADWSA;
	goto exit;
    }
#endif

    memset(&name, 0, sizeof(name));
    name.sin_family=AF_INET;
    name.sin_addr.s_addr=htonl(INADDR_ANY);
    if (ac==2)
    {
	if ((rc=resolve_host(args, &name))!=0)
	    goto exit;
	port=args+1;
    }
    else
	port=args;
    if ((rc=resolve_port(port, 1, &name.sin_port))!=0)
	goto exit;
    if ((sock=socket(AF_INET, SOCK_STREAM, 0))==-1)
    {
	rc=RC_NOSOCK;
	goto exit1;
    }
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (const char *) &one, sizeof(one));
    if (bind(sock, (struct sockaddr *) &name, sizeof(name))==-1)
    {
	sokclose(sock);
	rc=RC_NOBIND;
	goto exit1;
    }
    if (listen(sock, 5)==-1)
    {
	sokclose(sock);
	rc=RC_NOLISTEN;
	goto exit1;
    }
    if (getsockname(sock, (struct sockaddr *) &name, &namelen)==-1)
    {
	sokclose(sock);
	rc=RC_NOBIND;
	goto exit1;
    }
    if ((fd_id=XSL_CALL(rxu_addfd)(sock, NULL, NULL, sokclose))==-1)
    {
	sokclose(sock);
	rc=RC_BADFD;
	goto exit;
    }
    if (add_listener(fd_id, sock, (int) ntohs(name.sin_port))<0)
    {
	sokclose(sock);
	rc=RC_NOMEM;
	goto exit;
    }

    o.type=CINTTYPE;
    o.val.intvalue=fd_id;
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;

exit1:
#ifdef NT
    sprintf(errorinfo, "(%i)", WSAGetLastError());
#else
    sprintf(errorinfo, "(%i)", errno);
#endif

exit:
#ifdef NT
    WSACleanup();
#endif
    XSL_CALL(rxu_setnull)(&o, CSTRINGTYPE);
    XSL_CALL(rxu_pushresult)(stk, &o);
    return rc;
}

/*
**  return bound port of a listener descriptor: net:port(lfd)
*/
DLLDECL int port(fgw_stacktype *stk)
{
    exprstack_t *args, o;
    listener_t *lst;
    int ac, fd_id, n=0;

    args=XSL_CALL(rxu_arglist)(stk, &ac);
    memset(&o, 0, sizeof(o));
    if (ac!=1)
    {
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BFINV;
    }
    fd_id=XSL_CALL(rxu_toint)(args, &n);
    if (n || !(lst=find_listener(fd_id)))
    {
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BADFD;
    }
    o.type=CINTTYPE;
    o.val.intvalue=lst->port;
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;
}

/*
**  accept a connection on a listener descriptor: net:accept(lfd)
*/
DLLDECL int accept_sock(fgw_stacktype *stk)
{
    exprstack_t *args, o;
    listener_t *lst;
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
    if (n || !(lst=find_listener(fd_id)))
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
    if ((csock=accept(lst->sock, NULL, NULL))==-1)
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
    if ((cfd_id=XSL_CALL(rxu_addfd)(csock, sokread, sokwrite, sokclose))==-1)
    {
	sokclose(csock);
	XSL_CALL(rxu_setnull)(&o, CINTTYPE);
	XSL_CALL(rxu_pushresult)(stk, &o);
	return RC_BADFD;
    }
    o.type=CINTTYPE;
    o.val.intvalue=cfd_id;
    XSL_CALL(rxu_pushresult)(stk, &o);
    return 0;
}

/*
** returns error message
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
