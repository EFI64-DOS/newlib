// SPDX-License-Identifier: GPL-2.0-only
#pragma once
#include <stdint.h>

enum { ACCOUNT_LOGIN, ACCOUNT_SU, ACCOUNT_CHANGE, ACCOUNT_CREATE };
typedef struct {
    char name[32], password[128], replacement[128];
    uint32_t uid, gid;
    char home[128], shell[128];
} OsAccount;
