// SPDX-License-Identifier: MIT
#pragma once
#include <stdint.h>

enum { ACCOUNT_LOGIN, ACCOUNT_SU, ACCOUNT_CHANGE, ACCOUNT_CREATE, ACCOUNT_PROFILE,
       ACCOUNT_LOCK, ACCOUNT_UNLOCK, ACCOUNT_STATUS, ACCOUNT_MAX_DAYS, ACCOUNT_EXPIRE,
       ACCOUNT_ADD_LOCKED, ACCOUNT_CHANGE_EXPIRED, ACCOUNT_CANCEL, ACCOUNT_SUDO,
       ACCOUNT_PWFEEDBACK, ACCOUNT_LAST=ACCOUNT_PWFEEDBACK };
typedef struct {
    char name[32], password[128], replacement[128];
    uint32_t uid, gid;
    char home[128], shell[128];
} OsAccount;
