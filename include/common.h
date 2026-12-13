#ifndef COMMON_H_
#define COMMON_H_

#include "port_libc.h"

#include "types.h"
#include "enums.h"
#include "structs.h"
#include "variables.h"
#include "macros.h"
#include "ld_addrs.h"
#include "functions.h"
#ifndef TARGET_PC // the ports have <math.h> (port_libc.h)
#include "libc_math.h"
#endif

#endif //COMMON_H_
