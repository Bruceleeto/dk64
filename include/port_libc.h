// The ports' libc for the game code (TARGET_PC): the real headers (newlib and KOS on the Dreamcast, glibc on the
// PC), as DKR and OoT do, in place of include/libc (which the N64 build keeps).
//
// The game's own memcpy, memset, strlen and vsprintf are left out on the ports; the libc's do the same job. Its
// malloc, free and rand are its own (the game heap and its random sequence), so they keep their behaviour under
// dk64_ names. Included first by common.h and functions.h, before any of the game's declarations.
#ifndef PORT_LIBC_H
#define PORT_LIBC_H
#ifdef TARGET_PC

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <math.h>
#include <float.h>
#ifdef _arch_dreamcast
#include <sh4zam/shz_sh4zam.h>
#endif

#define malloc dk64_malloc
#define free dk64_free
#define rand dk64_rand

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#define M_PIF 3.14159265358979323846f

#endif
#endif
