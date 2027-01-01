/* Platform Nintendo 3DS (libctru): dua layar 32 bit, romfs, kartu SD, murotal lewat NDSP. */
#include <3ds.h>
#include "gfx.h"
#include <fcntl.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#define DIR3 "sdmc:/3ds/Tilawah/"
static u32 fa[DTW * DH], fbb[DBW * DH]; static u8 *data; static u32 dlen;

/* ================= berkas ================= */
int plat_read(u32 off, void *p, u32 n) { if (off > dlen) return 0; if (n > dlen - off) n = dlen - off; memcpy(p, data + off, n); return n; }
void plat_save(const void *p, int n) { FILE *f = fopen(DIR3 "save.tmp", "wb"); if (!f) return; int ok = (int)fwrite(p, 1, n, f) == n; if (fclose(f)) ok = 0; if (ok) { remove(DIR3 "save.dat"); rename(DIR3 "save.tmp", DIR3 "save.dat"); } }
static int rd(const char *a, void *p, int n) { FILE *f = fopen(a, "rb"); if (!f) return 0; int r = fread(p, 1, n, f); fclose(f); return r; }
int plat_load(void *p, int n) { int r = rd(DIR3 "save.dat", p, n); return r == n ? r : rd(DIR3 "save.tmp", p, n); }

/* ================= layar ================= */
static void blit1(int s) {                             /* layar 3DS disimpan per kolom, dari bawah ke atas */
    u16 a, b; u32 *o = (u32 *)gfxGetFramebuffer(s ? GFX_BOTTOM : GFX_TOP, GFX_LEFT, &a, &b); int w = s ? DBW : DTW; const u32 *q = fb[s];
    for (int x = 0; x < w; x += 8) for (int y = 0; y < DH; y++) { const u32 *p = q + x + (DH - 1 - y) * w; u32 *d = o + x * DH + y; for (int i = 0; i < 8; i++, d += DH) *d = __builtin_bswap32(p[i]); }      /* per 8 kolom: ramah singgahan */
    GSPGPU_FlushDataCache(o, w * DH * 4); gfxScreenSwapBuffers(s ? GFX_BOTTOM : GFX_TOP, false);
}
static void blit(int m) { if (m & 1) blit1(0); if (m & 2) blit1(1); }
void plat_busy(const char *s) { (void)s; }

/* ================= murotal ================= */
#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"
#define NB 24
#define SPF MINIMP3_MAX_SAMPLES_PER_FRAME
static ndspWaveBuf wb[NB]; static s16 *pcmbuf, pcm[SPF]; static int sound, wr, queued, asur = -1, playing, paused, more, hz; static FILE *af; static u32 aoff[290], a0, a1, apos, dsmp, done; static u8 ibuf[4096]; static int inpos, infill; static mp3dec_t dec;
const char *aud_why(void) { return sound ? "Murotal surah ini belum disalin" : "Butuh DSP firmware (BACA_DULU)"; }
int aud_open(int s, int n) {
    if (!sound) return 0; if (af && asur == s) return 1; if (af) fclose(af); af = 0; char b[64]; if (s < 0) strcpy(b, "romfs:/contoh.mur"); else snprintf(b, sizeof b, DIR3 "murotal/%03d.mur", s + 1);      /* -1: suara contoh tajwid */ FILE *f = fopen(b, "rb"); if (!f) return 0;
    u32 h[2]; size_t z = n + 2; if (fread(h, 4, 2, f) != 2 || memcmp(h, "MUR1", 4) || h[1] != (u32)n || fread(aoff, 4, z, f) != z || fseek(f, 0, SEEK_END) || ftell(f) != (long)aoff[n + 1]) { fclose(f); return 0; } af = f; asur = s; return 1;
}
static void reap(void) { while (queued) { ndspWaveBuf *w = &wb[(wr - queued + NB) % NB]; if (w->status != NDSP_WBUF_DONE) break; done += w->nsamples; w->status = NDSP_WBUF_FREE; queued--; } }
static void aud_pump(int max) {
    if (!sound || !playing) return; reap(); if (paused) return;
    while (max-- && more && queued < NB) {
        if (infill - inpos < 2048 && apos < a1) { memmove(ibuf, ibuf + inpos, infill - inpos); infill -= inpos; inpos = 0; u32 n = sizeof ibuf - infill; if (n > a1 - apos) n = a1 - apos; n = fread(ibuf + infill, 1, n, af); if (!n) apos = a1; infill += n; apos += n; }
        mp3dec_frame_info_t in; int n = mp3dec_decode_frame(&dec, ibuf + inpos, infill - inpos, pcm, &in); if (!in.frame_bytes) { more = 0; break; } inpos += in.frame_bytes; if (!n) continue;
        if (in.hz != hz) { hz = in.hz; ndspChnSetRate(0, hz); }
        ndspWaveBuf *w = &wb[wr]; s16 *o = pcmbuf + wr * 1152; if (in.channels == 2) for (int i = 0; i < n; i++) o[i] = (pcm[2 * i] + pcm[2 * i + 1]) >> 1; else memcpy(o, pcm, n * 2);
        DSP_FlushDataCache(o, n * 2); memset(w, 0, sizeof *w); w->data_vaddr = o; w->nsamples = n; ndspChnWaveBufAdd(0, w); wr = (wr + 1) % NB; queued++; dsmp += n;
    }
}
void aud_play(int k) {
    ndspChnWaveBufClear(0); for (int i = 0; i < NB; i++) wb[i].status = NDSP_WBUF_FREE; wr = queued = 0; done = dsmp = 0; a0 = apos = aoff[k]; a1 = aoff[k + 1]; inpos = infill = 0; mp3dec_init(&dec); paused = 0; ndspChnSetPaused(0, false);
    playing = 1; more = af && !fseek(af, a0, SEEK_SET); aud_pump(8);
}
void aud_pause(int p) { if (!sound) return; paused = p; ndspChnSetPaused(0, p); }
void aud_stop(void) { if (!sound) return; ndspChnWaveBufClear(0); playing = more = queued = 0; if (af) fclose(af); af = 0; }
int aud_busy(void) { if (!playing) return 0; reap(); return more || queued; }
int aud_pm(void) { u32 used = apos - a0 - (infill - inpos), pl = done; if (queued) pl += ndspChnGetSamplePos(0); if (!used || !dsmp) return 0; u32 tot = (u32)((u64)dsmp * (a1 - a0) / used); return tot ? (int)((u64)pl * 1000 / tot) : 0; }
static void aud_init(void) {
    if (R_FAILED(ndspInit())) return; pcmbuf = linearAlloc(NB * 1152 * 2); if (!pcmbuf) return; sound = 1; hz = 22050; ndspSetOutputMode(NDSP_OUTPUT_STEREO); ndspChnReset(0); ndspChnSetInterp(0, NDSP_INTERP_POLYPHASE); ndspChnSetRate(0, hz); ndspChnSetFormat(0, NDSP_FORMAT_MONO_PCM16);
    float m[12] = {1, 1}; ndspChnSetMix(0, m);
}

/* ================= utama ================= */
static void fatal(const char *a) { gfxSetScreenFormat(GFX_BOTTOM, GSP_BGR8_OES); consoleInit(GFX_BOTTOM, NULL); printf("\n Tilawah\n\n %s\n\n Tekan START untuk keluar.\n", a); while (aptMainLoop()) { hidScanInput(); if (hidKeysDown() & KEY_START) break; gfxFlushBuffers(); gfxSwapBuffers(); gspWaitForVBlank(); } }
static void hook(APT_HookType t, void *p) { (void)p; if (t == APTHOOK_ONSUSPEND || t == APTHOOK_ONSLEEP) app_flush(); }      /* HOME atau layar ditutup: simpan dulu */
#ifdef BENCH
extern void bench(void);
#endif
int main(void) {
    osSetSpeedupEnable(true); gfxInit(GSP_RGBA8_OES, GSP_RGBA8_OES, false); gfxSet3D(false); fb[0] = fa; fb[1] = fbb; mkdir("sdmc:/3ds", 0777); mkdir("sdmc:/3ds/Tilawah", 0777); mkdir("sdmc:/3ds/Tilawah/murotal", 0777);
    for (int s = 0; s < 2; s++) { d_target(s); d_rect(0, 0, DTW, DH, HEX(0x0A443C)); } blit(3); gspWaitForVBlank();
    const char *e = "Data tidak terbaca."; if (R_SUCCEEDED(romfsInit())) { FILE *f = fopen("romfs:/quran.dat", "rb"); if (f) { fseek(f, 0, SEEK_END); dlen = ftell(f); rewind(f); setvbuf(f, 0, _IONBF, 0); data = malloc(dlen); if (data && fread(data, 1, dlen, f) == dlen) e = app_init(); else e = "Memori tidak cukup."; fclose(f); } }
    if (e) { fatal(e); gfxExit(); return 1; } aud_init(); static aptHookCookie ck; aptHook(&ck, hook, 0);
#ifdef BENCH
    bench();
#endif
    static const u32 K[12] = {KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_A, KEY_B, KEY_X, KEY_Y, KEY_L | KEY_ZL, KEY_R | KEY_ZR, KEY_START, KEY_SELECT}; int m = app_update(0) | 3, tx = 0, ty = 0; app_draw(m);
    while (aptMainLoop()) {
        blit(m); gspWaitForVBlank(); aud_pump(3); hidScanInput(); u32 h = hidKeysHeld(), k = 0; for (int i = 0; i < 12; i++) if (h & K[i]) k |= 1u << i;
        int on = (h & KEY_TOUCH) != 0; if (on) { touchPosition t; hidTouchRead(&t); tx = t.px; ty = t.py; } app_touch(on, tx, ty);
        m = app_update(k); if (m) app_draw(m);
    }
    app_flush(); aptUnhook(&ck); if (sound) { ndspChnWaveBufClear(0); ndspExit(); } romfsExit(); gfxExit(); return 0;
}
