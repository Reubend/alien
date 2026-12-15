/*
 * bench/os_net/baselines/lwip_cfg/arch/cc.h -- POSIX C11 arch shim for NO_SYS=1 lwIP.
 */
#ifndef ALIEN_LWIP_ARCH_CC_H
#define ALIEN_LWIP_ARCH_CC_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define LWIP_NO_STDDEF_H   0
#define LWIP_NO_STDINT_H   0
#define LWIP_NO_INTTYPES_H 0
#define LWIP_NO_LIMITS_H   0
#define LWIP_NO_CTYPE_H    0

#define LWIP_PLATFORM_DIAG(x)   do { } while (0)
#define LWIP_PLATFORM_ASSERT(x) do { fprintf(stderr, "lwip assert: %s\n", (x)); abort(); } while (0)
#define LWIP_RAND()             ((uint32_t)rand())

#endif /* ALIEN_LWIP_ARCH_CC_H */
