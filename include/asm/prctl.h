// SPDX-License-Identifier: MIT
#pragma once
#define ARCH_SET_GS 0x1001
#define ARCH_SET_FS 0x1002
// EDOS main stack bounds as [base, size] in bytes.
// Affinity uses two unsigned words [tid, logical CPU mask].
#define ARCH_EDOS_GET_AFFINITY 0x4545
#define ARCH_EDOS_SET_AFFINITY 0x4546
// Two unsigned words: online CPUs and configured CPUs.
#define ARCH_EDOS_CPU_COUNTS 0x4547
#define ARCH_EDOS_STACK 0x4544
#define ARCH_GET_FS 0x1003
#define ARCH_GET_GS 0x1004
#ifdef __cplusplus
extern "C"
#endif
int arch_prctl(int,unsigned long long);
