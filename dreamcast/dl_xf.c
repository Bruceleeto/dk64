// The display-list walk's vertex maths (dreamcast/dl.c) on sh4zam's matrix unit. Its own file: sh4zam's headers and
// the N64's can't share one.
#include <sh4zam/shz_sh4zam.h>

typedef struct {
    float x, y, z, w; // clip space
    float sx, sy;     // screen pixels, when w is past the near plane
} DlXf;

/** n vertices (the N64's 16-byte Vtx: x, y, z first) through mvp, and onto the screen as ax * x / w + bx. */
void dl_transform(const float *mvp, const short *vtx, int n, DlXf *out, unsigned int outStride, float nearW, float ax,
                  float bx, float ay, float by) {
    int i;

    shz_xmtrx_load_4x4((const shz_mat4x4_t *)mvp);
    for (i = 0; i < n; i++, vtx += 8) {
        DlXf *d = (DlXf *)((char *)out + i * outStride);
        shz_vec4_t c = shz_xmtrx_transform_vec4(shz_vec4_init(vtx[0], vtx[1], vtx[2], 1.0f));

        d->x = c.x;
        d->y = c.y;
        d->z = c.z;
        d->w = c.w;
        if (c.w >= nearW) {
            float iw = shz_invf_fsrra(c.w);
            d->sx = c.x * iw * ax + bx;
            d->sy = c.y * iw * ay + by;
        }
    }
}
