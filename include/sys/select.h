// SPDX-License-Identifier: GPL-2.0-only
#ifndef _SYS_SELECT_H
#define _SYS_SELECT_H
#include <sys/_timeval.h>
#include <sys/_sigset.h>
#ifndef _SIGSET_T_DECLARED
#define _SIGSET_T_DECLARED
typedef __sigset_t sigset_t;
#endif
// Two 32-bit words, matching the existing EDOS Newlib fd_set layout.
#define FD_SETSIZE 64
typedef struct { unsigned int bits[2]; } fd_set;
#define FD_SET(n,s) ((s)->bits[(n)/32]|=1u<<((n)%32))
#define FD_CLR(n,s) ((s)->bits[(n)/32]&=~(1u<<((n)%32)))
#define FD_ISSET(n,s) (!!((s)->bits[(n)/32]&(1u<<((n)%32))))
#define FD_ZERO(s) do { fd_set *_set=(s); _set->bits[0]=_set->bits[1]=0; } while (0)
#define FD_COPY(a,b) (*(b)=*(a))
#ifdef __cplusplus
extern "C"
#endif
int select(int,fd_set *,fd_set *,fd_set *,struct timeval *);
#endif
