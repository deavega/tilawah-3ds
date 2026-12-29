/* Perender piksel 32 bit: layar atas 400x240, bawah 320x240. */
#include "gfx.h"
u32 *fb[2]; static u32 *F; static int W, l0, l1, c0, c1 = DH;
void d_target(int s) { F = fb[s]; W = s ? DBW : DTW; l0 = c0 = 0; l1 = W; c1 = DH; }
void d_clip(int x, int y, int w, int h) { if (!w) { l0 = c0 = 0; l1 = W; c1 = DH; return; } l0 = x < 0 ? 0 : x; c0 = y < 0 ? 0 : y; l1 = x + w > W ? W : x + w; c1 = y + h > DH ? DH : y + h; }
static inline u32 mix(u32 d, u32 c, u32 a) { u32 b = 256 - a, rb = ((d & 0xff00ff) * b + (c & 0xff00ff) * a) >> 8, g = ((d & 0xff00) * b + (c & 0xff00) * a) >> 8; return 0xff000000u | (rb & 0xff00ff) | (g & 0xff00); }      /* a: 0..256 */
void d_rect(int x, int y, int w, int h, u32 c) {
    if (x < l0) w -= l0 - x, x = l0; if (y < c0) h -= c0 - y, y = c0; if (x + w > l1) w = l1 - x; if (y + h > c1) h = c1 - y; if (w <= 0 || h <= 0) return;
    u32 a = c >> 24, *d = F + y * W + x; if (a == 255) { for (; h--; d += W) for (int i = 0; i < w; i++) d[i] = c; return; } a += a >> 7; for (; h--; d += W) for (int i = 0; i < w; i++) d[i] = mix(d[i], c, a);
}
void d_grad(int x, int y, int w, int h, u32 t, u32 b) { for (int j = 0; j < h; j++) d_rect(x, y + j, w, 1, 0xff000000u | (mix(t, b, j * 256 / h) & 0xffffff)); }
void d_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c) {
    int d; if ((d = l0 - x) > 0) u += d, w -= d, x = l0; if ((d = c0 - y) > 0) v += d, h -= d, y = c0; if (x + w > l1) w = l1 - x; if (y + h > c1) h = c1 - y; if (w <= 0 || h <= 0) return;
    u32 al = c >> 24; al += al >> 7; const u8 *p = t->px + v * t->w + u; u32 *q = F + y * W + x, k = c | 0xff000000u;
    for (; h--; p += t->w, q += W) for (int i = 0; i < w; i++) { u32 a = p[i]; if (!a) continue; a = (a + (a >> 7)) * al >> 8; q[i] = a >= 256 ? k : mix(q[i], k, a); }
}
