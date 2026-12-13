// mtxLookDirPosF: C from the decomp_dk64 repo (its src/global/110F00_matrix.c), built with its headers (imported/include).
// Every other function and all data there are declarations only.
#ifndef NMOFF_mtxLookDirPosF
#include "common.h"
#include "actor.h"
#include "proto/global/110F00_matrix.h"
void mtxScaleTranslateF(f32 mf[4][4], f32 sx, f32 sy, f32 sz, f32 x, f32 y, f32 z);
void mtxScaleTranslateL(Mtx *m, f32 sx, f32 sy, f32 sz, f32 x, f32 y, f32 z);
void mtxMulAffineAliasSafeF(f32 a[4][4], f32 b[4][4], f32 dst[4][4]);
void mtxMulAffineF(f32 a[4][4], f32 b[4][4], f32 dst[4][4]);
void mtxTransformPointF(f32 mf[4][4], f32 *px, f32 *py, f32 *pz);
void mtxRotateXRatioF(f32 mf[4][4], f32 y, f32 z, f32 dist);
void mtxRotateYRatioF(f32 mf[4][4], f32 z, f32 x, f32 dist);
void mtxRotateZRatioF(f32 mf[4][4], f32 x, f32 y, f32 dist);
void mtxRotateXRatioL(Mtx *m, f32 y, f32 z, f32 dist);
void mtxRotateYRatioL(Mtx *m, f32 z, f32 x, f32 dist);
void mtxRotateZRatioL(Mtx *m, f32 x, f32 y, f32 dist);
void mtxRotateXDegF(f32 mf[4][4], f32 angle);
void mtxRotateYDegF(f32 mf[4][4], f32 angle);
void mtxRotateZDegF(f32 mf[4][4], f32 angle);
void mtxRotateXDegL(Mtx *m, f32 angle);
void mtxRotateYDegL(Mtx *m, f32 angle);
void mtxRotateZDegL(Mtx *m, f32 angle);
void mtxIdentityF(f32 mf[4][4]);
void mtxIdentityL(Mtx *m);
void mtxTranslateF(f32 mf[4][4], f32 x, f32 y, f32 z);
void mtxTranslateL(Mtx *m, f32 x, f32 y, f32 z);
void mtxLookDirF(f32 view[4][4], f32 cam[4][4], f32 dx, f32 dy, f32 dz);
void mtxLookDirL(Mtx *view, Mtx *cam, f32 dx, f32 dy, f32 dz);


void mtxLookDirPosF(f32 view[4][4], f32 cam[4][4], f32 dx, f32 dy, f32 dz, f32 px, f32 py, f32 pz) {
    f32 pad[3];
    f32 t;
    f32 m00;
    f32 m10;
    f32 m20;
    f32 inv;
    f32 m11;
    f32 m21;
    f32 m02;
    f32 m12;
    f32 m22;

    if ((dx == 0.0f) && (dz == 0.0f)) {
        if (dy == 0.0f) {
            mtxIdentityF(view);
            mtxIdentityF(cam);
            return;
        }
        m00 = 1.0f;
        m10 = 0.0f;
        m20 = 0.0f;
        m11 = 0.0f;
        m21 = -1.0f;
        m02 = 0.0f;
        m12 = 1.0f;
        m22 = 0.0f;
    } else {
        inv = 1.0 / sqrtf((dx * dx) + (dy * dy) + (dz * dz));
        dx = dx * inv;
        dy = dy * inv;
        dz = dz * inv;
        m11 = sqrtf((dx * dx) + (dz * dz));
        inv = 1.0 / m11;
        t = -dx * inv;
        m00 = -dz * inv;
        m10 = dy * t;
        m21 = -dy;
        m02 = -t;
        m12 = dy * m00;
        m20 = -dx;
        m22 = -dz;
    }
    view[0][0] = m00;
    view[1][0] = m10;
    view[2][0] = m20;
    view[3][0] = -px;
    view[0][1] = 0.0f;
    view[1][1] = m11;
    view[2][1] = m21;
    view[0][2] = m02;
    view[3][1] = -py;
    view[1][2] = m12;
    t = -pz;
    view[2][2] = m22;
    view[0][3] = 0.0f;
    view[3][2] = t;
    view[3][3] = 1.0f;
    view[1][3] = 0.0f;
    view[2][3] = 0.0f;
    cam[0][0] = m00;
    cam[3][0] = (px * m00) + (pz * m02);
    cam[1][0] = 0.0f;
    cam[2][0] = m02;
    cam[0][1] = m10;
    cam[1][1] = m11;
    cam[2][1] = m12;
    cam[3][1] = (px * m10) + (py * m11) + (pz * m12);
    cam[0][2] = m20;
    cam[1][2] = m21;
    cam[2][2] = m22;
    cam[0][3] = 0.0f;
    cam[1][3] = 0.0f;
    cam[3][2] = (px * m20) + (py * m21) + (pz * m22);
    cam[3][3] = 1.0f;
    cam[2][3] = 0.0f;
}
void mtxLookDirPosL(Mtx *view, Mtx *cam, f32 dx, f32 dy, f32 dz, f32 px, f32 py, f32 pz);

#endif
