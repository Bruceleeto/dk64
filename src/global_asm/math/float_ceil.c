#include "common.h"

f32 floatCeil(f32 arg0) {
    s32 temp_f4;

    temp_f4 = arg0;
    if (0.00001f < (arg0 - (f32) temp_f4)) {
        temp_f4++;
    }
    return temp_f4;
}
