// SPDX-License-Identifier: GPL-2.0-only
#include "os_api.h"
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/select.h>
#include <poll.h>
#include <sched.h>
#include <signal.h>
#include <linux/futex.h>
#include <asm/prctl.h>
#include <errno.h>
#include <stdarg.h>

extern int edos_deliver_signal(void);
extern intptr_t edos_clone(const OsClone *,int (*)(void *),void *);
_Static_assert(sizeof(struct pollfd)==sizeof(OsPollFd) && sizeof(fd_set)==sizeof(OsFdSet),"descriptor ABI");
_Static_assert(sizeof(struct timeval)==sizeof(OsTimeout) && sizeof(struct timespec)==sizeof(OsTimeout),"timeout ABI");
_Static_assert(SYS_SIGRETURN==78 && SYS_CLONE==79 && SYS_EXIT_GROUP==84,"assembly syscall numbers");
static intptr_t checked(intptr_t value) {
    if (value<0) {
        int error=efi64dos_syscall(SYS_ERROR,0,0,0);
        if (error==EINTR) edos_deliver_signal();
        errno=error;
    }
    return value;
}
#define CALL(op,a,b,c) checked(efi64dos_syscall(SYS_##op,(uintptr_t)(a),(uintptr_t)(b),(uintptr_t)(c)))
void *mmap(void *addr,size_t size,int prot,int flags,int fd,off_t offset) {
    OsMap request={(uintptr_t)addr,size,prot,flags,fd,0,offset};
    return (void *)CALL(MMAP,&request,0,0);
}
int munmap(void *addr,size_t size) { return CALL(MUNMAP,addr,size,0); }
int mprotect(void *addr,size_t size,int prot) { return CALL(MPROTECT,addr,size,prot); }
int msync(void *addr,size_t size,int flags) { return CALL(MSYNC,addr,size,flags); }
int poll(struct pollfd *fds,nfds_t n,int ms) { return CALL(POLL,fds,n,ms); }
int select(int n,fd_set *in,fd_set *out,fd_set *except,struct timeval *timeout) {
    OsSelect r={(uintptr_t)in,(uintptr_t)out,(uintptr_t)except,(uintptr_t)timeout};
    return CALL(SELECT,n,&r,0);
}
int sigreturn(void) { return CALL(SIGRETURN,0,0,0); }
int sigprocmask(int how,const sigset_t *mask,sigset_t *old) { return CALL(SIGMASK,how,mask,old); }
int arch_prctl(int op,unsigned long long addr) { return CALL(ARCH_PRCTL,op,addr,0); }
int gettid(void) { return CALL(GETTID,0,0,0); }
int set_tid_address(int *addr) { return CALL(SET_TID_ADDRESS,addr,0,0); }
int futex(volatile int *addr,int op,int val,const struct timespec *timeout,volatile int *addr2,int val3) {
    OsFutex r={(uintptr_t)addr,(uintptr_t)timeout,(uintptr_t)addr2,op,val,val3,0};
    return CALL(FUTEX,&r,0,0);
}
int clone(int (*fn)(void *),void *stack,int flags,void *arg,...) {
    if (!fn || !stack) { errno=EINVAL; return -1; }
    OsClone r={.stack=(uintptr_t)stack&~15ull,.flags=flags};
    va_list ap;
    va_start(ap,arg);
    if (flags&(CLONE_PARENT_SETTID|CLONE_SETTLS|CLONE_CHILD_SETTID|CLONE_CHILD_CLEARTID))
        r.ptid=(uintptr_t)va_arg(ap,int *);
    if (flags&(CLONE_SETTLS|CLONE_CHILD_SETTID|CLONE_CHILD_CLEARTID))
        r.tls=(uintptr_t)va_arg(ap,void *);
    if (flags&(CLONE_CHILD_SETTID|CLONE_CHILD_CLEARTID))
        r.ctid=(uintptr_t)va_arg(ap,int *);
    va_end(ap);
    return checked(edos_clone(&r,fn,arg));
}
