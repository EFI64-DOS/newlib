// SPDX-License-Identifier: GPL-2.0-only
#include <errno.h>
#include <signal.h>

// Use the same disposition table as signal() and raise().
int sigaction(int sig, const struct sigaction *act, struct sigaction *old) {
    if (act && (act->sa_flags || act->sa_mask)) {
        errno = ENOTSUP;
        return -1;
    }
    void (*previous)(int) = signal(sig, act ? act->sa_handler : SIG_IGN);
    if (previous == SIG_ERR) return -1;
    if (!act) signal(sig, previous);
    if (old) *old = (struct sigaction){.sa_handler = previous};
    return 0;
}
