/* tests/game/test_android_jni_lifecycle.c -- Full-lifecycle ASan/UBSan test of Android JNI + GLES3 host.
 *
 * Compiles and links directly against production ext/game/android/jni/alien_game_jni.c and
 * ext/game/android/jni/alien_game_gles3.c with -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined.
 */
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "jni.h"
#include "alien_game_abi.h"

/* Production GLES3 parser entrypoint from ext/game/android/jni/alien_game_gles3.c */
typedef struct AgGlesRenderer AgGlesRenderer;
extern int ag_gles3_parse_agdl(AgGlesRenderer *ren, const uint8_t *dl, uint32_t len);

/* Production JNI entrypoints from ext/game/android/jni/alien_game_jni.c */
extern jint Java_org_alienlang_games_AlienGameBridge_nativeBoot(JNIEnv *env, jclass cls, jint seed, jint vw, jint vh);
extern jlong Java_org_alienlang_games_AlienGameBridge_nativeGlInit(JNIEnv *env, jclass cls);
extern void Java_org_alienlang_games_AlienGameBridge_nativeGlDrawAgdl(
    JNIEnv *env, jclass cls, jlong handle, jbyteArray agdlArr, jint vw, jint vh);
extern void Java_org_alienlang_games_AlienGameBridge_nativeGlDestroy(JNIEnv *env, jclass cls, jlong handle);
extern jbyteArray Java_org_alienlang_games_AlienGameBridge_nativeStepAndRender(
    JNIEnv *env, jclass cls, jbyteArray aginArr, jint dtUs);
extern jbyteArray Java_org_alienlang_games_AlienGameBridge_nativeStepWithOvr(
    JNIEnv *env, jclass cls, jbyteArray aginArr, jbyteArray agovArr, jint dtUs);
extern void Java_org_alienlang_games_AlienGameBridge_nativeSynthSfxPcm(
    JNIEnv *env, jclass cls, jint sfxId, jint sampleRate, jshortArray pcmOut);

/* Track mock allocations so ASan/LSan confirms zero leaks. */
static struct MockByteArray *g_allocs[32];
static int g_nallocs = 0;
static jboolean g_exc = 0;

static void mock_free_all(void) {
    for (int i = 0; i < g_nallocs; i++) {
        free(g_allocs[i]->data);
        free(g_allocs[i]);
    }
    g_nallocs = 0;
}

static jsize mock_GetArrayLength(JNIEnv *env, jarray arr) {
    (void)env;
    return arr ? ((struct MockByteArray *)arr)->len : 0;
}
static void mock_GetByteArrayRegion(JNIEnv *env, jbyteArray arr, jsize start, jsize len, jbyte *buf) {
    (void)env;
    assert(arr && start >= 0 && len >= 0 && start + len <= arr->len);
    memcpy(buf, arr->data + start, (size_t)len);
}
static void mock_SetByteArrayRegion(JNIEnv *env, jbyteArray arr, jsize start, jsize len, const jbyte *buf) {
    (void)env;
    assert(arr && start >= 0 && len >= 0 && start + len <= arr->len);
    memcpy(arr->data + start, buf, (size_t)len);
}
static void mock_SetShortArrayRegion(JNIEnv *env, jshortArray arr, jsize start, jsize len, const jshort *buf) {
    (void)env;
    assert(arr && start >= 0 && len >= 0 && start + len <= arr->len);
    memcpy(arr->data + start, buf, (size_t)len * sizeof(jshort));
}
static jbyteArray mock_NewByteArray(JNIEnv *env, jsize len) {
    (void)env;
    assert(g_nallocs < 32);
    struct MockByteArray *a = (struct MockByteArray *)calloc(1, sizeof(*a));
    assert(a != NULL);
    a->len = len;
    a->data = (jbyte *)calloc((size_t)(len > 0 ? len : 1), 1);
    assert(a->data != NULL);
    g_allocs[g_nallocs++] = a;
    return a;
}
static jboolean mock_ExceptionCheck(JNIEnv *env) { (void)env; return g_exc; }
static void mock_ExceptionClear(JNIEnv *env) { (void)env; g_exc = 0; }

/* Stubbed AlienGames C11 ABI implementing deterministic multi-pass AGDL v1 output. */
static int g_booted = 0;
static int g_step_count = 0;
static int g_ovr_seen = 0;
static int g_force_large_frame = 0;
static int g_last_needed = 0;

static void w_u16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)(v & 255u); p[1] = (uint8_t)(v >> 8); }
static void w_u32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 255u); p[1] = (uint8_t)((v >> 8) & 255u);
    p[2] = (uint8_t)((v >> 16) & 255u); p[3] = (uint8_t)((v >> 24) & 255u);
}
static void w_f32(uint8_t *p, float f) { uint32_t u = 0; memcpy(&u, &f, 4); w_u32(p, u); }

int32_t alien_lib_init(void) { g_booted = 1; return 0; }
int32_t ag_abi_version(void) { return AG_ABI_VERSION; }
int32_t ag_init(int32_t seed, int32_t vw, int32_t vh) {
    return (seed > 0 && vw >= 120 && vh >= 120) ? 0 : AG_ERR_BAD_INPUT;
}
int32_t ag_step(const uint8_t *in_buf, int32_t in_len, const uint8_t *ovr_buf, int32_t ovr_len, int32_t dt_us) {
    if (!in_buf || in_len < 64 || dt_us <= 0) return AG_ERR_BAD_INPUT;
    if (ovr_buf && ovr_len >= 16) g_ovr_seen++;
    g_step_count++;
    return 0;
}
int32_t ag_last_needed(void) { return g_last_needed; }

static int emit_test_agdl(uint8_t *out, int32_t cap, int extra_tris) {
    int n_cmds = 6 + extra_tris;
    /* AGDL v1 wire sizes: header(40) + clear(8) + glow(28) + triZ(32) + alpha(32) + add(32) + sfx(20) + extra_tris*32 */
    int need = 40 + 8 + 28 + 32 + 32 + 32 + 20 + extra_tris * 32;
    g_last_needed = need;
    if (need > cap) return AG_ERR_BUF_TOO_SMALL;
    memset(out, 0, (size_t)need);
    w_u32(out + 0, AG_MAGIC_AGDL);
    w_u16(out + 4, 1); /* AGDL v1 */
    w_u16(out + 6, 0); /* flags */
    w_u32(out + 8, (uint32_t)n_cmds);
    w_u32(out + 12, (uint32_t)need);
    w_u32(out + 16, 360u); /* vw */
    w_u32(out + 20, 560u); /* vh */
    w_u32(out + 24, 65536u); /* alphaQ16 = 1.0 */
    w_u32(out + 28, (uint32_t)g_step_count); /* tick */
    w_u32(out + 36, (uint32_t)g_ovr_seen); /* mutatorGen */
    int o = 40;
    /* 1. Clear / backdrop color (op=1, len=8) */
    out[o] = 1; w_u32(out + o + 4, 0x050918ffu); o += 8;
    /* 2. Dynamic point light / glow halo (op=8, len=28; pushes 14-seg additive disc = 42 verts) */
    out[o] = 8;
    w_f32(out + o + 4, 180.0f); w_f32(out + o + 8, 240.0f);
    w_f32(out + o + 12, 16.0f); w_f32(out + o + 16, 220.0f);
    w_u32(out + o + 20, 0x38bdf8ffu); w_f32(out + o + 24, 1.5f); o += 28;
    /* 3. Opaque depth32 triangle (op=5, blend=0, z16=12000, len=32; 3 depth verts) */
    out[o] = 5; out[o + 1] = 0; w_u16(out + o + 2, 12000);
    w_f32(out + o + 4, 100.0f); w_f32(out + o + 8, 120.0f);
    w_f32(out + o + 12, 260.0f); w_f32(out + o + 16, 120.0f);
    w_f32(out + o + 20, 180.0f); w_f32(out + o + 24, 300.0f);
    w_u32(out + o + 28, 0x34d399ffu); o += 32;
    /* 4. Translucent 2D triangle (op=5, blend=0, z16=0, len=32; 3 alpha verts) */
    out[o] = 5; out[o + 1] = 0; w_u16(out + o + 2, 0);
    w_f32(out + o + 4, 80.0f); w_f32(out + o + 8, 150.0f);
    w_f32(out + o + 12, 220.0f); w_f32(out + o + 16, 150.0f);
    w_f32(out + o + 20, 150.0f); w_f32(out + o + 24, 280.0f);
    w_u32(out + o + 28, 0xf43f5e99u); o += 32;
    /* 5. Additive HDR triangle (op=5, blend=1, z16=0, len=32; 3 additive verts) */
    out[o] = 5; out[o + 1] = 1; w_u16(out + o + 2, 0);
    w_f32(out + o + 4, 120.0f); w_f32(out + o + 8, 90.0f);
    w_f32(out + o + 12, 240.0f); w_f32(out + o + 16, 90.0f);
    w_f32(out + o + 20, 180.0f); w_f32(out + o + 24, 210.0f);
    w_u32(out + o + 28, 0x38bdf8ccu); o += 32;
    /* 6. SFX event (op=10, a=sfx_id=7, len=20) */
    out[o] = 10; out[o + 1] = 7; o += 20;
    for (int i = 0; i < extra_tris; i++) {
        out[o] = 5; out[o + 1] = 1; w_u16(out + o + 2, 0);
        w_f32(out + o + 4, 10.0f + (float)(i & 63)); w_f32(out + o + 8, 20.0f);
        w_f32(out + o + 12, 40.0f + (float)(i & 63)); w_f32(out + o + 16, 20.0f);
        w_f32(out + o + 20, 25.0f + (float)(i & 63)); w_f32(out + o + 24, 50.0f);
        w_u32(out + o + 28, 0xa855f7aau); o += 32;
    }
    assert(o == need);
    return need;
}

int32_t ag_render(uint8_t *out_buf, int32_t out_cap) {
    return emit_test_agdl(out_buf, out_cap, g_force_large_frame ? 260 : 0);
}

int main(void) {
    struct JNINativeInterface_ vt = {
        mock_GetArrayLength,
        mock_GetByteArrayRegion,
        mock_SetByteArrayRegion,
        mock_SetShortArrayRegion,
        mock_NewByteArray,
        mock_ExceptionCheck,
        mock_ExceptionClear,
    };
    JNIEnv env_val = &vt;
    JNIEnv *env = &env_val;

    /* 1. Boot + GL init */
    assert(Java_org_alienlang_games_AlienGameBridge_nativeBoot(NULL, NULL, 1337, 360, 560) == AG_ERR_INTERNAL);
    assert(Java_org_alienlang_games_AlienGameBridge_nativeBoot(env, NULL, 1337, 360, 560) == 0);
    assert(g_booted == 1);
    jlong glh = Java_org_alienlang_games_AlienGameBridge_nativeGlInit(env, NULL);
    assert(glh != 0);

    /* 2. Normal AGIN step + render + GLES3 parse (verify non-zero parsed geometry!) */
    jbyte agin_raw[64] = {0};
    struct MockByteArray agin = { 64, agin_raw };
    jbyteArray frame1 = Java_org_alienlang_games_AlienGameBridge_nativeStepAndRender(env, NULL, &agin, 16667);
    assert(frame1 != NULL && frame1->len >= 40);
    int verts1 = ag_gles3_parse_agdl((AgGlesRenderer *)(uintptr_t)glh, (const uint8_t *)frame1->data, (uint32_t)frame1->len);
    assert(verts1 == 51); /* 14-seg glow disc (42) + depth tri (3) + alpha tri (3) + add tri (3) */
    Java_org_alienlang_games_AlienGameBridge_nativeGlDrawAgdl(env, NULL, glh, frame1, 360, 560);

    /* 3. Hot-reload override path (AGOV) + BUF_TOO_SMALL (>8192 B) heap-resize retry */
    jbyte agov_raw[32] = {0};
    struct MockByteArray agov = { 32, agov_raw };
    g_force_large_frame = 1;
    jbyteArray frame2 = Java_org_alienlang_games_AlienGameBridge_nativeStepWithOvr(env, NULL, &agin, &agov, 16667);
    assert(frame2 != NULL && frame2->len > 8192);
    assert(g_ovr_seen == 1);
    int verts2 = ag_gles3_parse_agdl((AgGlesRenderer *)(uintptr_t)glh, (const uint8_t *)frame2->data, (uint32_t)frame2->len);
    assert(verts2 == 51 + 260 * 3);
    Java_org_alienlang_games_AlienGameBridge_nativeGlDrawAgdl(env, NULL, glh, frame2, 360, 560);

    /* 4. Reject corrupt AGDL version & truncated buffers safely (zero crash / zero UB) */
    jbyte bad_raw[40] = {0};
    struct MockByteArray bad = { 40, bad_raw };
    assert(ag_gles3_parse_agdl((AgGlesRenderer *)(uintptr_t)glh, (const uint8_t *)bad.data, (uint32_t)bad.len) < 0);
    Java_org_alienlang_games_AlienGameBridge_nativeGlDrawAgdl(env, NULL, glh, &bad, 360, 560);
    Java_org_alienlang_games_AlienGameBridge_nativeGlDrawAgdl(env, NULL, 0, frame1, 360, 560);

    /* 5. Deterministic FM SFX PCM synthesis & clamp checks (sfxId out-of-range + valid) */
    jshort pcm_raw[512] = {0};
    struct MockShortArray pcm = { 512, pcm_raw };
    Java_org_alienlang_games_AlienGameBridge_nativeSynthSfxPcm(env, NULL, 7, 44100, &pcm);
    int peak = 0;
    for (int i = 0; i < 512; i++) {
        int a = pcm_raw[i] < 0 ? -pcm_raw[i] : pcm_raw[i];
        if (a > peak) peak = a;
    }
    assert(peak > 100 && peak <= 32767);
    /* Clamp sfxId=999 -> 32 without UB */
    Java_org_alienlang_games_AlienGameBridge_nativeSynthSfxPcm(env, NULL, 999, 44100, &pcm);

    /* 6. Clean GLES3 teardown + zero-handle idempotency */
    Java_org_alienlang_games_AlienGameBridge_nativeGlDestroy(env, NULL, glh);
    Java_org_alienlang_games_AlienGameBridge_nativeGlDestroy(env, NULL, 0);
    mock_free_all();

    printf("[PASS] test_android_jni_lifecycle: 7 JNI symbols, Z32+PointLight+Alpha+Add+SFX, >8KiB resize retry, corrupt reject, FM PCM peak=%d (-Wall -Wextra -Werror)\n", peak);
    return 0;
}
