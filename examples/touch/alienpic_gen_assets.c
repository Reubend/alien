/* examples/touch/alienpic_gen_assets.c -- Deterministic AlienPic photo generator (640x480).
 * Uses exact single-pass Bezier polyline signed-distance fields so the Alien logo
 * (docs/assets/alien-logo.svg nested teal parentheses + 3-stroke slanted alien eyes)
 * renders cleanly with bioluminescent glow across 6 alien worlds.
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#define W 640
#define H 480

static uint8_t img[H][W][3];

static float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
static float lerpf(float a, float b, float t) { return a + (b - a) * t; }
static float smoothstep(float e0, float e1, float x) {
    float t = clampf((x - e0) / (e1 - e0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

static uint32_t hash2(int x, int y) {
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}
static float h01(int x, int y) { return (hash2(x, y) & 0xFFFF) / 65535.0f; }

static float vnoise(float x, float y) {
    int ix = (int)floorf(x), iy = (int)floorf(y);
    float fx = x - ix, fy = y - iy;
    fx = fx * fx * (3.0f - 2.0f * fx);
    fy = fy * fy * (3.0f - 2.0f * fy);
    float a = h01(ix, iy), b = h01(ix + 1, iy), c = h01(ix, iy + 1), d = h01(ix + 1, iy + 1);
    return lerpf(lerpf(a, b, fx), lerpf(c, d, fx), fy);
}

static float fbm(float x, float y, int oct) {
    float v = 0, amp = 0.5f, freq = 1.0f;
    for (int i = 0; i < oct; ++i) {
        v += amp * vnoise(x * freq, y * freq);
        freq *= 2.03f;
        amp *= 0.5f;
    }
    return v;
}

static void blend_px(int x, int y, float r, float g, float b, float a) {
    if (x < 0 || x >= W || y < 0 || y >= H || a <= 0.001f) return;
    a = clampf(a, 0.0f, 1.0f);
    img[y][x][0] = (uint8_t)clampf(img[y][x][0] * (1.0f - a) + r * a, 0.0f, 255.0f);
    img[y][x][1] = (uint8_t)clampf(img[y][x][1] * (1.0f - a) + g * a, 0.0f, 255.0f);
    img[y][x][2] = (uint8_t)clampf(img[y][x][2] * (1.0f - a) + b * a, 0.0f, 255.0f);
}

static void add_px(int x, int y, float r, float g, float b, float a) {
    if (x < 0 || x >= W || y < 0 || y >= H || a <= 0.001f) return;
    img[y][x][0] = (uint8_t)clampf(img[y][x][0] + r * a, 0.0f, 255.0f);
    img[y][x][1] = (uint8_t)clampf(img[y][x][1] + g * a, 0.0f, 255.0f);
    img[y][x][2] = (uint8_t)clampf(img[y][x][2] + b * a, 0.0f, 255.0f);
}

static float seg_dist(float px, float py, float ax, float ay, float bx, float by, float *t_out) {
    float vx = bx - ax, vy = by - ay;
    float wx = px - ax, wy = py - ay;
    float len2 = vx * vx + vy * vy;
    float t = (len2 > 1e-6f) ? clampf((wx * vx + wy * vy) / len2, 0.0f, 1.0f) : 0.0f;
    if (t_out) *t_out = t;
    float dx = px - (ax + t * vx), dy = py - (ay + t * vy);
    return sqrtf(dx * dx + dy * dy);
}

static void draw_capsule(float x0, float y0, float x1, float y1, float rad,
                         float r0, float g0, float b0, float r1, float g1, float b1,
                         float glow_rad, float glow_a) {
    float pad = rad + glow_rad + 2.0f;
    int ix0 = (int)floorf(fminf(x0, x1) - pad), ix1 = (int)ceilf(fmaxf(x0, x1) + pad);
    int iy0 = (int)floorf(fminf(y0, y1) - pad), iy1 = (int)ceilf(fmaxf(y0, y1) + pad);
    if (ix0 < 0) ix0 = 0;
    if (ix1 >= W) ix1 = W - 1;
    if (iy0 < 0) iy0 = 0;
    if (iy1 >= H) iy1 = H - 1;
    for (int y = iy0; y <= iy1; ++y) {
        for (int x = ix0; x <= ix1; ++x) {
            float t = 0;
            float d = seg_dist(x + 0.5f, y + 0.5f, x0, y0, x1, y1, &t);
            float cr = lerpf(r0, r1, t), cg = lerpf(g0, g1, t), cb = lerpf(b0, b1, t);
            if (glow_rad > 0.5f && d < rad + glow_rad) {
                float ga = powf(1.0f - smoothstep(rad * 0.7f, rad + glow_rad, d), 1.6f) * glow_a;
                add_px(x, y, cr, cg, cb, ga);
            }
            if (d < rad + 1.2f) {
                float a = 1.0f - smoothstep(rad - 0.8f, rad + 0.8f, d);
                blend_px(x, y, cr, cg, cb, a);
            }
        }
    }
}

static void draw_disc(float cx, float cy, float rad, float r, float g, float b, float alpha) {
    int ix0 = (int)floorf(cx - rad - 2), ix1 = (int)ceilf(cx + rad + 2);
    int iy0 = (int)floorf(cy - rad - 2), iy1 = (int)ceilf(cy + rad + 2);
    if (ix0 < 0) ix0 = 0;
    if (ix1 >= W) ix1 = W - 1;
    if (iy0 < 0) iy0 = 0;
    if (iy1 >= H) iy1 = H - 1;
    for (int y = iy0; y <= iy1; ++y) {
        for (int x = ix0; x <= ix1; ++x) {
            float d = hypotf(x + 0.5f - cx, y + 0.5f - cy);
            if (d < rad + 1.5f) {
                float a = (1.0f - smoothstep(rad - 0.9f, rad + 0.9f, d)) * alpha;
                blend_px(x, y, r, g, b, a);
            }
        }
    }
}

static void draw_glow(float cx, float cy, float rad, float r, float g, float b, float alpha) {
    int ix0 = (int)floorf(cx - rad), ix1 = (int)ceilf(cx + rad);
    int iy0 = (int)floorf(cy - rad), iy1 = (int)ceilf(cy + rad);
    if (ix0 < 0) ix0 = 0;
    if (ix1 >= W) ix1 = W - 1;
    if (iy0 < 0) iy0 = 0;
    if (iy1 >= H) iy1 = H - 1;
    for (int y = iy0; y <= iy1; ++y) {
        for (int x = ix0; x <= ix1; ++x) {
            float d = hypotf(x + 0.5f - cx, y + 0.5f - cy) / rad;
            if (d < 1.0f) {
                float g2 = powf(1.0f - d, 2.2f) * alpha;
                add_px(x, y, r, g, b, g2);
            }
        }
    }
}

typedef struct { float cx, cy, scale, tilt; } Xform;

static void xform_pt(const Xform *xf, float sx, float sy, float *ox, float *oy) {
    float lx = (sx - 64.0f) * xf->scale;
    float ly = (sy - 64.0f) * xf->scale;
    float c = cosf(xf->tilt), s = sinf(xf->tilt);
    *ox = xf->cx + lx * c - ly * s;
    *oy = xf->cy + lx * s + ly * c;
}

/* Single-pass polyline SDF renderer -> ZERO overlapping glow blowout, razor-sharp SVG strokes! */
static void draw_polyline_sdf(const float *xs, const float *ys, int npts,
                              float rad, float r0, float g0, float b0,
                              float r1, float g1, float b1,
                              float glow_rad, float glow_a) {
    float xlo = xs[0], xhi = xs[0], ylo = ys[0], yhi = ys[0];
    for (int i = 1; i < npts; ++i) {
        if (xs[i] < xlo) xlo = xs[i];
        if (xs[i] > xhi) xhi = xs[i];
        if (ys[i] < ylo) ylo = ys[i];
        if (ys[i] > yhi) yhi = ys[i];
    }
    float pad = rad + glow_rad + 2.0f;
    int ix0 = (int)floorf(xlo - pad), ix1 = (int)ceilf(xhi + pad);
    int iy0 = (int)floorf(ylo - pad), iy1 = (int)ceilf(yhi + pad);
    if (ix0 < 0) ix0 = 0;
    if (ix1 >= W) ix1 = W - 1;
    if (iy0 < 0) iy0 = 0;
    if (iy1 >= H) iy1 = H - 1;

    for (int y = iy0; y <= iy1; ++y) {
        for (int x = ix0; x <= ix1; ++x) {
            float px = x + 0.5f, py = y + 0.5f;
            float best_d = 1e9f, best_t = 0.0f;
            for (int i = 0; i < npts - 1; ++i) {
                float lt = 0;
                float d = seg_dist(px, py, xs[i], ys[i], xs[i+1], ys[i+1], &lt);
                if (d < best_d) {
                    best_d = d;
                    best_t = ((float)i + lt) / (float)(npts - 1);
                }
            }
            if (best_d > pad) continue;
            float cr = lerpf(r0, r1, best_t), cg = lerpf(g0, g1, best_t), cb = lerpf(b0, b1, best_t);
            if (glow_rad > 0.5f && best_d < rad + glow_rad) {
                float ga = powf(1.0f - smoothstep(rad * 0.8f, rad + glow_rad, best_d), 1.8f) * glow_a;
                add_px(x, y, cr, cg, cb, ga);
            }
            if (best_d < rad + 1.1f) {
                float a = 1.0f - smoothstep(rad - 0.7f, rad + 0.7f, best_d);
                blend_px(x, y, cr, cg, cb, a);
            }
        }
    }
}

static void draw_2cubic_svg(const Xform *xf,
                            float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3,
                            float x4, float y4, float x5, float y5, float x6, float y6,
                            float sw, float r0, float g0, float b0, float r1, float g1, float b1,
                            float glow_r, float glow_a) {
    float xs[49], ys[49];
    for (int i = 0; i <= 24; ++i) {
        float t = (float)i / 24.0f, u = 1.0f - t;
        float sx = u*u*u*x0 + 3*u*u*t*x1 + 3*u*t*t*x2 + t*t*t*x3;
        float sy = u*u*u*y0 + 3*u*u*t*y1 + 3*u*t*t*y2 + t*t*t*y3;
        xform_pt(xf, sx, sy, &xs[i], &ys[i]);
    }
    for (int i = 1; i <= 24; ++i) {
        float t = (float)i / 24.0f, u = 1.0f - t;
        float sx = u*u*u*x3 + 3*u*u*t*x4 + 3*u*t*t*x5 + t*t*t*x6;
        float sy = u*u*u*y3 + 3*u*u*t*y4 + 3*u*t*t*y5 + t*t*t*y6;
        xform_pt(xf, sx, sy, &xs[24 + i], &ys[24 + i]);
    }
    draw_polyline_sdf(xs, ys, 49, sw * xf->scale * 0.5f, r0, g0, b0, r1, g1, b1,
                      glow_r * xf->scale, glow_a);
}

static void draw_quad_svg(const Xform *xf,
                          float x0, float y0, float x1, float y1, float x2, float y2,
                          float sw, float r, float g, float b, float glow_r, float glow_a) {
    float xs[17], ys[17];
    for (int i = 0; i <= 16; ++i) {
        float t = (float)i / 16.0f, u = 1.0f - t;
        float sx = u*u*x0 + 2*u*t*x1 + t*t*x2;
        float sy = u*u*y0 + 2*u*t*y1 + t*t*y2;
        xform_pt(xf, sx, sy, &xs[i], &ys[i]);
    }
    draw_polyline_sdf(xs, ys, 17, sw * xf->scale * 0.5f, r, g, b, r, g, b,
                      glow_r * xf->scale, glow_a);
}

static void draw_alien_character(float cx, float cy, float size, float tilt, int pose,
                                 float accent_r, float accent_g, float accent_b) {
    float s = size / 128.0f;
    Xform xf = {cx, cy, s, tilt};

    float neck_x, neck_y, hip_x, hip_y;
    xform_pt(&xf, 64, 114, &neck_x, &neck_y);
    xform_pt(&xf, 64, 178, &hip_x, &hip_y);

    /* Subtle atmospheric teal aura behind character */
    draw_glow(cx, cy + 6 * s, 96 * s, 20, 195, 178, 0.24f);

    if (pose == 4) {
        /* Sleek glowing teal hover-skiff under the pilot alien! */
        float sx0, sy0, sx1, sy1;
        xform_pt(&xf, -10, 176, &sx0, &sy0);
        xform_pt(&xf, 138, 166, &sx1, &sy1);
        draw_glow((sx0+sx1)*0.5f, (sy0+sy1)*0.5f + 16*s, 80*s, 45, 225, 210, 0.40f);
        draw_capsule(sx0, sy0, sx1, sy1, 13*s, 15, 42, 62, 30, 74, 96, 4*s, 0.16f);
        draw_capsule(sx0+8*s, sy0-3*s, sx1-8*s, sy1-3*s, 4.5f*s, 45, 212, 191, 153, 246, 228, 9*s, 0.35f);
    }

    if (pose != 4) {
        float lhx, lhy, lfx, lfy, rhx, rhy, rfx, rfy;
        xform_pt(&xf, 50, 172, &lhx, &lhy); xform_pt(&xf, 42, 226, &lfx, &lfy);
        xform_pt(&xf, 78, 172, &rhx, &rhy); xform_pt(&xf, 86, 226, &rfx, &rfy);
        draw_capsule(lhx, lhy, lfx, lfy, 10.5f*s, 11, 36, 48, 15, 56, 68, 0, 0);
        draw_capsule(rhx, rhy, rfx, rfy, 10.5f*s, 11, 36, 48, 15, 56, 68, 0, 0);
        draw_capsule(lhx, lhy, lfx, lfy, 3.0f*s, 45, 212, 191, 20, 184, 166, 3*s, 0.2f);
        draw_capsule(rhx, rhy, rfx, rfy, 3.0f*s, 45, 212, 191, 20, 184, 166, 3*s, 0.2f);
    }

    float lsx, lsy, rsx, rsy, lhx, lhy, rhx, rhy;
    xform_pt(&xf, 42, 130, &lsx, &lsy);
    xform_pt(&xf, 86, 130, &rsx, &rsy);
    if (pose == 0 || pose == 1) {
        xform_pt(&xf, 4, 86, &lhx, &lhy);
        xform_pt(&xf, 118, 146, &rhx, &rhy);
    } else if (pose == 2) {
        xform_pt(&xf, 14, 156, &lhx, &lhy);
        xform_pt(&xf, 124, 92, &rhx, &rhy);
    } else if (pose == 3) {
        xform_pt(&xf, 12, 146, &lhx, &lhy);
        xform_pt(&xf, 122, 86, &rhx, &rhy);
    } else if (pose == 4) {
        xform_pt(&xf, 12, 152, &lhx, &lhy);
        xform_pt(&xf, 118, 148, &rhx, &rhy);
    } else {
        xform_pt(&xf, 4, 102, &lhx, &lhy);
        xform_pt(&xf, 124, 102, &rhx, &rhy);
    }
    draw_capsule(lsx, lsy, lhx, lhy, 9.0f*s, 14, 48, 62, 20, 184, 166, 3*s, 0.16f);
    draw_capsule(rsx, rsy, rhx, rhy, 9.0f*s, 14, 48, 62, 20, 184, 166, 3*s, 0.16f);
    draw_disc(lhx, lhy, 8.0f*s, 94, 234, 212, 0.96f);
    draw_disc(rhx, rhy, 8.0f*s, 94, 234, 212, 0.96f);

    if (pose == 3) {
        draw_glow(rhx, rhy - 12*s, 42*s, accent_r, accent_g, accent_b, 0.55f);
        draw_disc(rhx, rhy - 10*s, 9.5f*s, 255, 250, 235, 0.96f);
    } else if (pose == 1) {
        draw_capsule(rhx-10*s, rhy-4*s, rhx+14*s, rhy-4*s, 8.5f*s, 24, 34, 48, 45, 58, 76, 0, 0);
        draw_disc(rhx+2*s, rhy-4*s, 5.5f*s, 56, 189, 248, 0.96f);
        draw_glow(rhx+2*s, rhy-4*s, 16*s, 125, 211, 252, 0.40f);
    }

    draw_capsule(neck_x, neck_y + 12*s, hip_x, hip_y, 23.5f*s, 10, 32, 46, 15, 48, 64, 3*s, 0.12f);
    draw_capsule(neck_x, neck_y + 14*s, hip_x, hip_y - 4*s, 18.5f*s, 15, 76, 86, 13, 118, 110, 0, 0);
    float c0x, c0y, c1x, c1y;
    xform_pt(&xf, 42, 120, &c0x, &c0y); xform_pt(&xf, 86, 120, &c1x, &c1y);
    draw_capsule(c0x, c0y, c1x, c1y, 7.0f*s, accent_r, accent_g, accent_b, accent_r, accent_g, accent_b, 4*s, 0.2f);
    float core_x, core_y;
    xform_pt(&xf, 64, 145, &core_x, &core_y);
    draw_glow(core_x, core_y, 16*s, 45, 212, 191, 0.48f);
    draw_disc(core_x, core_y, 6.0f*s, 153, 246, 228, 0.98f);

    /* Silky-smooth screen-space pixel iteration for dark obsidian-teal alien head core (ZERO grid!) */
    int R = (int)ceilf(66.0f * s) + 2;
    int px0 = (int)floorf(cx) - R, px1 = (int)ceilf(cx) + R;
    int py0 = (int)floorf(cy) - R, py1 = (int)ceilf(cy) + R;
    if (px0 < 0) px0 = 0;
    if (px1 >= W) px1 = W - 1;
    if (py0 < 0) py0 = 0;
    if (py1 >= H) py1 = H - 1;
    float ct = cosf(-tilt), st = sinf(-tilt);
    for (int y = py0; y <= py1; ++y) {
        for (int x = px0; x <= px1; ++x) {
            float lx = (x + 0.5f) - cx, ly = (y + 0.5f) - cy;
            float sx = 64.0f + (lx * ct - ly * st) / s;
            float sy = 64.0f + (lx * st + ly * ct) / s;
            if (sy < 12.0f || sy > 115.0f) continue;
            float ny = (sy - 55.0f) / 57.0f;
            float half_w = (ny < 0.0f)
                ? 49.5f * sqrtf(clampf(1.0f - ny * ny * 1.18f, 0.0f, 1.0f))
                : 49.5f * powf(clampf(1.0f - ny * 0.96f, 0.0f, 1.0f), 0.64f);
            float dx = fabsf(sx - 64.0f);
            if (dx < half_w + 1.4f) {
                float a = (1.0f - smoothstep(half_w - 1.2f, half_w + 1.2f, dx)) * 0.92f;
                /* Subtle curved 3D sheen across glassy obsidian-teal face */
                float sheen = expf(-((sx - 48)*(sx - 48) + (sy - 34)*(sy - 34)) / 650.0f) * 0.35f;
                float rim = smoothstep(0.65f, 1.0f, dx / (half_w + 0.5f));
                float r = lerpf(8.0f, 18.0f, rim) + sheen * 45.0f;
                float g = lerpf(24.0f, 64.0f, rim) + sheen * 110.0f;
                float b = lerpf(36.0f, 76.0f, rim) + sheen * 115.0f;
                blend_px(x, y, r, g, b, a);
            }
        }
    }

    /* RAZOR-SHARP SINGLE-PASS SDF RENDERING OF EXACT alien-logo.svg STROKES! */
    /* Outer open parentheses ( ): #14b8a6 -> #0f766e */
    draw_2cubic_svg(&xf, 56, 14, 28, 14, 14, 28, 14, 52, 14, 81, 30, 103, 56, 114,
                    6.8f, 45, 212, 191, 15, 138, 128, 7.5f, 0.34f);
    draw_2cubic_svg(&xf, 72, 14, 100, 14, 114, 28, 114, 52, 114, 81, 98, 103, 72, 114,
                    6.8f, 45, 212, 191, 15, 138, 128, 7.5f, 0.34f);

    /* Inner nested parentheses ( ): #2dd4bf -> #0d9488 */
    draw_2cubic_svg(&xf, 51, 26, 33, 26, 25, 36, 25, 52, 25, 75, 36, 93, 51, 102,
                    4.6f, 94, 234, 212, 20, 184, 166, 5.5f, 0.28f);
    draw_2cubic_svg(&xf, 77, 26, 95, 26, 103, 36, 103, 52, 103, 75, 92, 93, 77, 102,
                    4.6f, 94, 234, 212, 20, 184, 166, 5.5f, 0.28f);

    /* Iconic 3-stroke slanted alien eyes (exact alien-logo.svg quads!) */
    draw_quad_svg(&xf, 37, 53, 47, 49, 55, 58, 4.4f, 45, 212, 191, 5.0f, 0.35f);
    draw_quad_svg(&xf, 35, 58.5f, 45, 62, 55, 66.5f, 4.4f, 153, 246, 228, 6.5f, 0.45f);
    draw_quad_svg(&xf, 36, 66, 43, 74, 52, 73, 4.4f, 45, 212, 191, 5.0f, 0.35f);

    draw_quad_svg(&xf, 91, 53, 81, 49, 73, 58, 4.4f, 45, 212, 191, 5.0f, 0.35f);
    draw_quad_svg(&xf, 93, 58.5f, 83, 62, 73, 66.5f, 4.4f, 153, 246, 228, 6.5f, 0.45f);
    draw_quad_svg(&xf, 92, 66, 85, 74, 76, 73, 4.4f, 45, 212, 191, 5.0f, 0.35f);

    if (pose == 5) {
        float hr = 68.0f * s;
        for (int y = (int)(cy - hr - 3); y <= (int)(cy + hr + 3); ++y) {
            for (int x = (int)(cx - hr - 3); x <= (int)(cx + hr + 3); ++x) {
                float d = hypotf(x + 0.5f - cx, y + 0.5f - cy);
                if (fabsf(d - hr) < 2.4f) {
                    float a = (1.0f - fabsf(d - hr) / 2.4f) * 0.72f;
                    blend_px(x, y, 186, 242, 255, a);
                } else if (d < hr) {
                    float rim = smoothstep(hr * 0.75f, hr, d);
                    add_px(x, y, 140, 235, 255, rim * 0.14f);
                }
            }
        }
        draw_disc(cx - 28*s, cy - 34*s, 10*s, 235, 252, 255, 0.42f);
    }
}

static void draw_ufo(float cx, float cy, float sc) {
    draw_glow(cx, cy + 5*sc, 28*sc, 45, 212, 191, 0.38f);
    draw_capsule(cx - 22*sc, cy, cx + 22*sc, cy, 6.5f*sc, 71, 85, 105, 148, 163, 184, 3*sc, 0.2f);
    draw_disc(cx, cy - 5*sc, 9*sc, 153, 246, 228, 0.85f);
    for (int k = -2; k <= 2; ++k)
        draw_disc(cx + k * 7.5f * sc, cy + 1.5f * sc, 2.0f * sc, 94, 234, 212, 0.95f);
}

static void draw_ringed_planet(float cx, float cy, float rad, float tilt,
                               float r0, float g0, float b0, float r1, float g1, float b1) {
    for (int y = (int)(cy - rad - 4); y <= (int)(cy + rad + 4); ++y) {
        for (int x = (int)(cx - rad - 4); x <= (int)(cx + rad + 4); ++x) {
            float dx = x + 0.5f - cx, dy = y + 0.5f - cy;
            float d = hypotf(dx, dy);
            if (d < rad + 1.5f) {
                float a = 1.0f - smoothstep(rad - 1.0f, rad + 1.0f, d);
                float nx = dx / rad, ny = dy / rad;
                float band = 0.5f + 0.5f * sinf(ny * 9.0f + fbm(nx * 2.5f + 3.0f, ny * 2.5f, 3) * 2.2f);
                float lit = clampf(0.35f - nx * 0.55f - ny * 0.35f, 0.08f, 1.0f);
                blend_px(x, y, lerpf(r0, r1, band) * lit, lerpf(g0, g1, band) * lit, lerpf(b0, b1, band) * lit, a);
            }
        }
    }
    float ct = cosf(tilt), st = sinf(tilt);
    for (int y = (int)(cy - rad * 1.6f); y <= (int)(cy + rad * 1.6f); ++y) {
        for (int x = (int)(cx - rad * 2.4f); x <= (int)(cx + rad * 2.4f); ++x) {
            float dx = x + 0.5f - cx, dy = y + 0.5f - cy;
            float rx = dx * ct + dy * st, ry = (-dx * st + dy * ct) * 3.4f;
            float d = hypotf(rx, ry);
            float pd = hypotf(dx, dy);
            if (d > rad * 1.25f && d < rad * 2.15f) {
                if (pd < rad - 0.5f && (-dx * st + dy * ct) < 0) continue;
                float ring_a = sinf(((d - rad * 1.25f) / (rad * 0.9f)) * 3.14159f) * 0.65f;
                float stripe = 0.7f + 0.3f * sinf(d * 0.7f);
                blend_px(x, y, 220 * stripe, 235 * stripe, 255 * stripe, ring_a);
            }
        }
    }
}

/* PHOTO 0: Europa Nebula Lagoon */
static void render_photo_0(void) {
    for (int y = 0; y < H; ++y) {
        float fy = (float)y / H;
        for (int x = 0; x < W; ++x) {
            float fx = (float)x / W;
            float r = lerpf(8, 22, fy), g = lerpf(14, 34, fy), b = lerpf(42, 74, fy);
            if (fy < 0.64f) {
                float aur = sinf(fx * 7.0f + fbm(fx * 3.2f, fy * 2.5f, 3) * 3.8f);
                float band = expf(-powf((fy - 0.25f - 0.08f * aur) / 0.14f, 2.0f));
                r += band * (30 + 95 * smoothstep(0.45f, 0.9f, fx));
                g += band * (205 - 65 * smoothstep(0.55f, 1.0f, fx));
                b += band * (195 + 45 * fx);
                if (h01(x * 3, y * 3) > 0.9965f) {
                    float st = 160 + 95 * h01(x, y);
                    r += st; g += st; b += st;
                }
            } else {
                float wy = (fy - 0.64f) / 0.36f;
                float rip = sinf(wy * 55.0f + fbm(fx * 8.0f, wy * 5.0f, 3) * 4.5f) * 0.5f + 0.5f;
                r = lerpf(10, 26, rip) + 25 * smoothstep(0.5f, 1.0f, fx);
                g = lerpf(32, 130, rip) * (1.0f - wy * 0.35f);
                b = lerpf(66, 175, rip);
            }
            img[y][x][0] = (uint8_t)clampf(r, 0, 255);
            img[y][x][1] = (uint8_t)clampf(g, 0, 255);
            img[y][x][2] = (uint8_t)clampf(b, 0, 255);
        }
    }
    draw_ringed_planet(150, 120, 56, -0.32f, 90, 165, 235, 180, 115, 245);
    draw_ufo(515, 92, 1.15f);
    for (int x = 0; x < W; ++x) {
        float fx = (float)x / W;
        float mh = 0.64f - 0.16f * fbm(fx * 5.5f + 1.2f, 0.7f, 4)
                         - 0.09f * expf(-powf((fx - 0.75f) / 0.18f, 2.0f));
        int y0 = (int)(mh * H), y1 = (int)(0.65f * H);
        for (int y = y0; y <= y1; ++y) {
            float sh = clampf((float)(y - y0) / (float)(y1 - y0 + 1), 0.0f, 1.0f);
            img[y][x][0] = (uint8_t)lerpf(22, 10, sh);
            img[y][x][1] = (uint8_t)lerpf(56, 20, sh);
            img[y][x][2] = (uint8_t)lerpf(86, 38, sh);
        }
    }
    for (int x = 0; x < W; ++x) {
        float fx = (float)x / W;
        int ly = (int)((0.83f + 0.04f * sinf(fx * 6.0f)) * H);
        for (int y = ly; y < H; ++y) {
            float d = (float)(y - ly) / (H - ly + 1);
            blend_px(x, y, lerpf(32, 12, d), lerpf(98, 30, d), lerpf(126, 48, d), 0.96f);
        }
    }
    draw_alien_character(430, 295, 110, 0.08f, 0, 244, 114, 182);
    draw_alien_character(308, 250, 152, -0.05f, 0, 250, 204, 21);
}

/* PHOTO 1 (HERO #1 & #13): Crimson Arch, Mars Prime */
static void render_photo_1(void) {
    for (int y = 0; y < H; ++y) {
        float fy = (float)y / H;
        for (int x = 0; x < W; ++x) {
            float fx = (float)x / W;
            float r, g, b;
            if (fy < 0.45f) {
                float t = fy / 0.45f;
                r = lerpf(48, 224, t); g = lerpf(24, 98, t); b = lerpf(88, 92, t);
            } else {
                float t = (fy - 0.45f) / 0.55f;
                r = lerpf(224, 255, t * 0.7f); g = lerpf(98, 178, t * 0.7f); b = lerpf(92, 86, t * 0.7f);
            }
            float cl = fbm(fx * 5.0f + 2.0f, fy * 7.5f, 3);
            if (fy < 0.55f && cl > 0.52f) {
                float ca = smoothstep(0.52f, 0.78f, cl) * 0.42f;
                r = lerpf(r, 255, ca); g = lerpf(g, 195, ca); b = lerpf(b, 145, ca);
            }
            img[y][x][0] = (uint8_t)clampf(r, 0, 255);
            img[y][x][1] = (uint8_t)clampf(g, 0, 255);
            img[y][x][2] = (uint8_t)clampf(b, 0, 255);
        }
    }
    draw_glow(225, 218, 128, 255, 210, 110, 0.65f);
    draw_disc(225, 218, 42, 255, 245, 195, 0.98f);
    draw_glow(430, 185, 65, 255, 145, 120, 0.55f);
    draw_disc(430, 185, 20, 255, 220, 190, 0.96f);

    /* Sleek domed Martian bio-habitats on distant ridge */
    int domes[3][3] = {{170, 345, 36}, {468, 345, 42}, {515, 348, 26}};
    for (int i = 0; i < 3; ++i) {
        float dx = domes[i][0], dy = domes[i][1], dr = domes[i][2];
        for (int y = (int)(dy - dr); y <= (int)dy; ++y)
            for (int x = (int)(dx - dr); x <= (int)(dx + dr); ++x) {
                float d = hypotf((x - dx)/dr, (y - dy)/dr);
                if (d < 1.0f) blend_px(x, y, 76, 38, 62, 0.9f);
            }
        draw_glow(dx, dy - dr * 0.45f, dr * 0.9f, 94, 234, 212, 0.35f);
    }
    draw_ufo(130, 102, 1.05f);

    /* Smooth sculpted Martian sandstone arch */
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            float nx = (x - 315.0f) / 260.0f;
            float ny = (y - 322.0f) / 238.0f;
            float rd = hypotf(nx, ny * 1.04f);
            float n = (fbm(x * 0.018f, y * 0.018f, 3) - 0.5f) * 0.11f;
            float e = rd + n;
            if (y < 372 && e > 0.72f && e < 1.12f) {
                float aa = smoothstep(0.72f, 0.74f, e) * (1.0f - smoothstep(1.10f, 1.12f, e));
                float strata = 0.80f + 0.20f * sinf(y * 0.16f + fbm(x * 0.018f, y * 0.018f, 2) * 3.0f);
                float rim = smoothstep(0.86f, 0.73f, e);
                blend_px(x, y, lerpf(135, 228, rim) * strata, lerpf(44, 104, rim) * strata, lerpf(40, 62, rim) * strata, aa);
            }
        }
    }
    for (int x = 0; x < W; ++x) {
        float fx = (float)x / W;
        int gy = (int)((0.74f + 0.03f * sinf(fx * 7.0f) - 0.03f * fbm(fx * 6.0f, 1.0f, 3)) * H);
        for (int y = gy; y < H; ++y) {
            float t = (float)(y - gy) / (H - gy + 1);
            float tx = 0.85f + 0.15f * fbm(fx * 18.0f, t * 8.0f, 3);
            img[y][x][0] = (uint8_t)clampf(lerpf(145, 76, t) * tx, 0, 255);
            img[y][x][1] = (uint8_t)clampf(lerpf(50, 24, t) * tx, 0, 255);
            img[y][x][2] = (uint8_t)clampf(lerpf(42, 34, t) * tx, 0, 255);
        }
    }
    draw_alien_character(325, 234, 168, -0.04f, 1, 251, 146, 60);
}

/* PHOTO 2: Neon Bazaar, Kepler-186f */
static void render_photo_2(void) {
    for (int y = 0; y < H; ++y) {
        float fy = (float)y / H;
        for (int x = 0; x < W; ++x) {
            img[y][x][0] = (uint8_t)lerpf(10, 22, fy);
            img[y][x][1] = (uint8_t)lerpf(10, 16, fy);
            img[y][x][2] = (uint8_t)lerpf(30, 54, fy);
        }
    }
    int blds[6][4] = {{0, 30, 130, 330}, {110, 75, 105, 285}, {205, 110, 80, 245},
                      {365, 95, 90, 260}, {445, 55, 100, 300}, {530, 20, 110, 340}};
    for (int i = 0; i < 6; ++i) {
        int bx = blds[i][0], by = blds[i][1], bw = blds[i][2], bh = blds[i][3];
        for (int y = by; y < by + bh && y < H; ++y)
            for (int x = bx; x < bx + bw && x < W; ++x)
                blend_px(x, y, 16 + (i%2)*6, 18 + (i%3)*5, 36 + (i%2)*12, 0.97f);
        /* Tiny lit cyberpunk apartment windows */
        for (int wy = by + 110; wy < by + bh - 20; wy += 22)
            for (int wx = bx + 14; wx < bx + bw - 14; wx += 18)
                if (h01(wx, wy) > 0.42f)
                    for (int dy = 0; dy < 10; ++dy)
                        for (int dx = 0; dx < 8; ++dx)
                            blend_px(wx+dx, wy+dy, 250, 220, 150, 0.35f);
        float sr = (i % 2 == 0) ? 244 : 34, sg = (i % 2 == 0) ? 63 : 211, sb = (i % 2 == 0) ? 158 : 238;
        draw_glow(bx + bw * 0.5f, by + 62, 62, sr, sg, sb, 0.38f);
        draw_capsule(bx + 18, by + 48, bx + bw - 18, by + 48, 7, sr, sg, sb, sr, sg, sb, 10, 0.42f);
        draw_capsule(bx + 26, by + 82, bx + bw - 26, by + 82, 4.5f, 250, 204, 21, 56, 189, 248, 7, 0.35f);
    }
    for (int y = 345; y < H; ++y) {
        float t = (float)(y - 345) / (H - 345);
        for (int x = 0; x < W; ++x) {
            float fx = (float)x / W;
            float rip = 0.65f + 0.35f * sinf(y * 0.35f + fbm(fx * 12, t * 5, 2) * 3.5f);
            float r = (18 + 145 * expf(-powf((fx - 0.18f)/0.16f, 2.0f)) + 85 * expf(-powf((fx - 0.82f)/0.16f, 2.0f))) * rip;
            float g = (24 + 45 * expf(-powf((fx - 0.18f)/0.16f, 2.0f)) + 165 * expf(-powf((fx - 0.5f)/0.25f, 2.0f))) * rip;
            float b = (52 + 125 * expf(-powf((fx - 0.18f)/0.16f, 2.0f)) + 195 * expf(-powf((fx - 0.82f)/0.18f, 2.0f))) * rip;
            img[y][x][0] = (uint8_t)clampf(r, 0, 255);
            img[y][x][1] = (uint8_t)clampf(g, 0, 255);
            img[y][x][2] = (uint8_t)clampf(b, 0, 255);
        }
    }
    draw_ufo(320, 72, 0.9f);
    draw_alien_character(318, 252, 162, 0.05f, 2, 244, 63, 158);
}

/* PHOTO 3: Crystal Forest, Pandora-9 */
static void render_photo_3(void) {
    for (int y = 0; y < H; ++y) {
        float fy = (float)y / H;
        for (int x = 0; x < W; ++x) {
            float fx = (float)x / W;
            float neb = fbm(fx * 3.5f, fy * 3.5f, 3);
            img[y][x][0] = (uint8_t)clampf(lerpf(14, 34, fy) + neb * 40, 0, 255);
            img[y][x][1] = (uint8_t)clampf(lerpf(12, 48, fy) + neb * 30, 0, 255);
            img[y][x][2] = (uint8_t)clampf(lerpf(48, 86, fy) + neb * 55, 0, 255);
        }
    }
    draw_glow(130, 95, 70, 165, 180, 252, 0.45f);
    draw_disc(130, 95, 28, 224, 231, 255, 0.94f);
    draw_disc(188, 128, 14, 196, 181, 253, 0.92f);

    int mush[4][4] = {{95, 390, 75, 0}, {530, 380, 88, 1}, {185, 420, 52, 1}, {445, 430, 48, 0}};
    for (int i = 0; i < 4; ++i) {
        float mx = mush[i][0], my = mush[i][1], mr = mush[i][2];
        float cr = mush[i][3] ? 232 : 56, cg = mush[i][3] ? 121 : 189, cb = mush[i][3] ? 249 : 248;
        draw_capsule(mx, my + 85, mx, my - mr * 0.45f, mr * 0.16f, 45, 40, 88, 95, 115, 175, 4, 0.2f);
        draw_glow(mx, my - mr * 0.55f, mr * 1.45f, cr, cg, cb, 0.42f);
        for (int y = (int)(my - mr * 1.15f); y <= (int)(my - mr * 0.35f); ++y) {
            for (int x = (int)(mx - mr); x <= (int)(mx + mr); ++x) {
                float dx = (x - mx) / mr, dy = (y - (my - mr * 0.42f)) / (mr * 0.68f);
                if (dy < 0 && dx * dx + dy * dy < 1.0f) {
                    float rim = smoothstep(0.55f, 1.0f, hypotf(dx, dy));
                    blend_px(x, y, lerpf(cr * 0.55f, cr, rim), lerpf(cg * 0.55f, cg, rim), lerpf(cb * 0.65f, cb, rim), 0.95f);
                }
            }
        }
    }
    for (int y = 370; y < H; ++y) {
        float t = (float)(y - 370) / (H - 370);
        for (int x = 0; x < W; ++x)
            blend_px(x, y, lerpf(16, 8, t), lerpf(62, 24, t), lerpf(68, 38, t), 0.92f);
    }
    for (int i = 0; i < 42; ++i) {
        float fx = h01(i * 17, 3) * W, fy = 60 + h01(i * 17, 9) * 350;
        draw_glow(fx, fy, 12, 110, 231, 183, 0.50f);
        draw_disc(fx, fy, 2.2f, 236, 253, 245, 0.95f);
    }
    draw_alien_character(310, 246, 158, -0.06f, 3, 192, 132, 252);
}

/* PHOTO 4: Cloud Citadel, Titan Sky: sleek floating diamond citadels + billowing golden clouds! */
static void render_photo_4(void) {
    for (int y = 0; y < H; ++y) {
        float fy = (float)y / H;
        for (int x = 0; x < W; ++x) {
            float fx = (float)x / W;
            float r = lerpf(24, 245, powf(fy, 0.85f));
            float g = lerpf(36, 170, powf(fy, 0.9f));
            float b = lerpf(98, 108, fy);
            if (fy > 0.55f) {
                float c = fbm(fx * 6.0f, fy * 5.0f, 4);
                float billow = smoothstep(0.32f, 0.78f, c);
                r = lerpf(r, 255, billow * 0.55f);
                g = lerpf(g, 218, billow * 0.55f);
                b = lerpf(b, 175, billow * 0.45f);
            }
            img[y][x][0] = (uint8_t)clampf(r, 0, 255);
            img[y][x][1] = (uint8_t)clampf(g, 0, 255);
            img[y][x][2] = (uint8_t)clampf(b, 0, 255);
        }
    }
    draw_ringed_planet(505, 112, 48, 0.25f, 245, 190, 120, 195, 120, 80);
    /* Sleek floating diamond sky-citadels with glowing anti-gravity rings */
    int cits[2][3] = {{132, 248, 66}, {516, 276, 54}};
    for (int i = 0; i < 2; ++i) {
        float ix = cits[i][0], iy = cits[i][1], ir = cits[i][2];
        draw_glow(ix, iy + ir * 0.4f, ir * 1.1f, 45, 212, 191, 0.35f);
        for (int y = (int)(iy - ir * 1.3f); y <= (int)(iy + ir * 0.9f); ++y) {
            for (int x = (int)(ix - ir); x <= (int)(ix + ir); ++x) {
                float dx = fabsf(x - ix) / ir;
                float dy = (y < iy) ? (iy - y) / (ir * 1.25f) : (y - iy) / (ir * 0.85f);
                if (dx + dy < 1.0f) {
                    float sh = (x < ix) ? 1.15f : 0.78f;
                    blend_px(x, y, 76 * sh, 98 * sh, 128 * sh, 0.96f);
                }
            }
        }
        draw_capsule(ix - ir * 1.1f, iy, ix + ir * 1.1f, iy, 3.8f, 94, 234, 212, 186, 250, 242, 8, 0.45f);
        draw_disc(ix, iy - ir * 1.25f, 5.5f, 153, 246, 228, 0.95f);
    }
    draw_ufo(215, 92, 0.95f);
    draw_alien_character(318, 226, 150, 0.10f, 4, 250, 204, 21);
}

/* PHOTO 5: Plasma Reef, Gliese-581: organic branching coral & kelp + bubble-helmet Alien! */
static void draw_coral_branch(float x, float y, float angle, float len, float rad,
                              int depth, float r, float g, float b) {
    if (depth <= 0 || len < 8.0f) return;
    float nx = x + cosf(angle) * len, ny = y + sinf(angle) * len;
    draw_capsule(x, y, nx, ny, rad, r, g, b, r * 1.1f, g * 1.1f, b * 1.1f, rad * 1.4f, 0.25f);
    draw_coral_branch(nx, ny, angle - 0.42f, len * 0.70f, rad * 0.68f, depth - 1, r, g, b);
    draw_coral_branch(nx, ny, angle + 0.38f, len * 0.68f, rad * 0.68f, depth - 1, r, g, b);
}

static void render_photo_5(void) {
    for (int y = 0; y < H; ++y) {
        float fy = (float)y / H;
        for (int x = 0; x < W; ++x) {
            float fx = (float)x / W;
            float ray = powf(fmaxf(0.0f, sinf(fx * 14.0f - fy * 4.5f)), 4.0f) * (1.0f - fy) * 0.45f;
            float r = lerpf(16, 6, fy) + ray * 70;
            float g = lerpf(155, 42, fy) + ray * 130;
            float b = lerpf(210, 96, fy) + ray * 110;
            img[y][x][0] = (uint8_t)clampf(r, 0, 255);
            img[y][x][1] = (uint8_t)clampf(g, 0, 255);
            img[y][x][2] = (uint8_t)clampf(b, 0, 255);
        }
    }
    int jellies[3][3] = {{115, 165, 34}, {525, 145, 40}, {505, 315, 26}};
    for (int i = 0; i < 3; ++i) {
        float jx = jellies[i][0], jy = jellies[i][1], jr = jellies[i][2];
        draw_glow(jx, jy, jr * 1.9f, 244, 114, 182, 0.45f);
        draw_disc(jx, jy, jr * 0.65f, 251, 182, 206, 0.78f);
        for (int t = -2; t <= 2; ++t)
            draw_capsule(jx + t * jr * 0.22f, jy + jr * 0.4f,
                         jx + t * jr * 0.30f + sinf(t * 1.7f) * 8, jy + jr * 1.85f,
                         2.2f, 244, 114, 182, 167, 139, 250, 4, 0.28f);
    }
    for (int x = 0; x < W; ++x) {
        float fx = (float)x / W;
        int cy = (int)((0.80f + 0.05f * sinf(fx * 9.0f) - 0.04f * fbm(fx * 10, 2, 3)) * H);
        for (int y = cy; y < H; ++y)
            blend_px(x, y, 18, 42, 78, 0.97f);
    }
    /* Organic branching glowing plasma corals framing left & right! */
    draw_coral_branch(75, 468, -1.48f, 58, 7.5f, 3, 244, 114, 182);
    draw_coral_branch(165, 474, -1.65f, 46, 6.0f, 3, 45, 212, 191);
    draw_coral_branch(470, 474, -1.42f, 48, 6.0f, 3, 251, 146, 60);
    draw_coral_branch(565, 468, -1.68f, 62, 7.5f, 3, 167, 139, 250);
    for (int i = 0; i < 24; ++i) {
        float bx = 40 + h01(i * 11, 5) * 560, by = 30 + h01(i * 11, 13) * 380;
        draw_disc(bx, by, 3.0f + h01(i, 7) * 5.0f, 210, 248, 255, 0.55f);
    }
    draw_alien_character(318, 232, 152, -0.08f, 5, 251, 113, 133);
}

static int wr_be32(FILE *f, uint32_t v) {
    uint8_t b[4] = {(uint8_t)((v >> 24) & 255), (uint8_t)((v >> 16) & 255),
                    (uint8_t)((v >> 8) & 255), (uint8_t)(v & 255)};
    return fwrite(b, 1, 4, f) == 4 ? 0 : -1;
}
static int wr_chunk(FILE *f, const char ty[4], const uint8_t *d, uint32_t len) {
    if (wr_be32(f, len) != 0) return -1;
    if (fwrite(ty, 1, 4, f) != 4) return -1;
    if (len > 0 && fwrite(d, 1, len, f) != len) return -1;
    uint32_t crc = (uint32_t)crc32(0, (const Bytef *)ty, 4);
    if (len > 0) crc = (uint32_t)crc32(crc, d, len);
    return wr_be32(f, crc);
}
static int save_png(const char *path) {
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    static const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    int rc = 0;
    size_t raw_sz = (size_t)H * (1U + (size_t)W * 3U);
    uint8_t *raw = (uint8_t *)malloc(raw_sz);
    uLongf zsz = compressBound((uLong)raw_sz);
    uint8_t *zbuf = (uint8_t *)malloc((size_t)zsz);
    if (!raw || !zbuf) { rc = -1; goto done; }
    for (int y = 0; y < H; ++y) {
        raw[(size_t)y * (1U + (size_t)W * 3U)] = 0;
        memcpy(raw + (size_t)y * (1U + (size_t)W * 3U) + 1U, img[y], (size_t)W * 3U);
    }
    if (compress2(zbuf, &zsz, raw, (uLong)raw_sz, 6) != Z_OK || zsz > UINT32_MAX) {
        rc = -1;
        goto done;
    }
    uint8_t ihdr[13] = {
        (uint8_t)((W >> 24) & 255), (uint8_t)((W >> 16) & 255),
        (uint8_t)((W >> 8) & 255),  (uint8_t)(W & 255),
        (uint8_t)((H >> 24) & 255), (uint8_t)((H >> 16) & 255),
        (uint8_t)((H >> 8) & 255),  (uint8_t)(H & 255),
        8, 2, 0, 0, 0
    };
    if (fwrite(sig, 1, 8, f) != 8 ||
        wr_chunk(f, "IHDR", ihdr, 13) != 0 ||
        wr_chunk(f, "IDAT", zbuf, (uint32_t)zsz) != 0 ||
        wr_chunk(f, "IEND", NULL, 0) != 0) {
        rc = -1;
    }
done:
    free(raw);
    free(zbuf);
    if (fclose(f) != 0) rc = -1;
    return rc;
}

int main(int argc, char **argv) {
    const char *dir = (argc > 1) ? argv[1] : ".";
    void (*fns[6])(void) = {render_photo_0, render_photo_1, render_photo_2,
                            render_photo_3, render_photo_4, render_photo_5};
    char p[512];
    for (int i = 0; i < 6; ++i) {
        memset(img, 0, sizeof(img));
        fns[i]();
        int n = snprintf(p, sizeof(p), "%s/photo_%d.png", dir, i);
        if (n < 0 || (size_t)n >= sizeof(p)) {
            fprintf(stderr, "alienpic_gen_assets: output path too long\n");
            return 1;
        }
        if (save_png(p) != 0) { perror(p); return 1; }
        printf("[OK] generated %s\n", p);
    }
    return 0;
}
