/* Include the common types at file scope without the runtime-only declarations. */
#include "rt_common.h"
#include "rt_cuda_jagged_bmm_attn.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(expr) do { \
    if (!(expr)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #expr); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static void check_launch_guards(RtState *st, const RtJagBmmAttnState *js) {
    const RtJagDtype bf16 = RT_JAG_DT_BF16;
    const RtJagAttnMode mode = RT_JAG_ATTN_SOFTMAX_FULL;
    /* Otherwise valid empty launches return success, so these inputs isolate the state guards. */
    CHECK(rt_cuda_jag_attn_fwd(st, js, bf16, bf16, 32,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1.0f, 1.0f, mode)
        == RT_JAG_CUDA_EINVAL);
    CHECK(rt_cuda_jag_attn_bwd(st, js, false, 32,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, mode) == RT_JAG_CUDA_EINVAL);
    CHECK(rt_cuda_jag_dense_bmm(st, js, bf16, bf16, false, false,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 1.0f, 1.0f) == RT_JAG_CUDA_EINVAL);
    CHECK(rt_cuda_jag_jagged_bmm(st, js, bf16, bf16, bf16,
        0, 0, 0, 0, 0, 0, 0, 0, 1.0f, 1.0f) == RT_JAG_CUDA_EINVAL);
}

static unsigned g_launches, g_last_gx, g_last_gy;

static CUresult mock_launch(CUfunction f, unsigned gx, unsigned gy, unsigned gz,
                            unsigned bx, unsigned by, unsigned bz, unsigned smem,
                            CUstream s, void **args, void **extra) {
    (void)f; (void)gz; (void)bx; (void)by; (void)bz; (void)smem; (void)s; (void)args; (void)extra;
    ++g_launches;
    g_last_gx = gx;
    g_last_gy = gy;
    return CUDA_SUCCESS;
}

/* K == 0 is an empty reduction: the launch must still run so out_jag receives its zero rows
 * (an early return left it stale); a negative K is rejected, and an empty output skips the launch. */
static void check_dense_bmm_empty_k(void) {
    static RtState st;
    RtJagBmmAttnState js = {.initialized = true};
    js.fn_jdbmm_bf16_ty0 = (CUfunction)(void *)&js;
    st.cu.cuLaunchKernel = mock_launch;
    const RtJagDtype bf16 = RT_JAG_DT_BF16;
    g_launches = 0;
    CHECK(rt_cuda_jag_dense_bmm(&st, &js, bf16, bf16, false, false, 1, 2, 3, 4,
        2, 70, 65, 0, 96, 1.0f, 1.0f) == CUDA_SUCCESS);
    CHECK(g_launches == 1 && g_last_gx == 4 && g_last_gy == 2);
    CHECK(rt_cuda_jag_dense_bmm(&st, &js, bf16, bf16, false, false, 1, 2, 3, 4,
        2, 70, 65, -1, 96, 1.0f, 1.0f) == RT_JAG_CUDA_EINVAL);
    CHECK(rt_cuda_jag_dense_bmm(&st, &js, bf16, bf16, false, false, 1, 2, 3, 4,
        2, 70, 65, 8, 0, 1.0f, 1.0f) == CUDA_SUCCESS);
    CHECK(g_launches == 1);
}

/* Hostile int64 overflow, uint32 grid truncation, negative count, and pre-launch validation guards. */
static void check_overflow_and_grid_guards(void) {
    static RtState st;
    RtJagBmmAttnState js = {.initialized = true};
    CUfunction dummy = (CUfunction)(void *)&js;
    js.fn_quant[0] = js.fn_quant[1] = dummy;
    js.fn_dequant[0] = js.fn_dequant[1] = dummy;
    js.fn_jdbmm_bf16_ty0 = dummy;
    js.fn_jjbmm_bf16_bf16 = dummy;
    js.fn_attn_fwd_bf16[1] = dummy;
    js.fn_attn_bwd_delta_bf16[1] = dummy;
    js.fn_attn_bwd_dq_bf16[1] = dummy;
    js.fn_attn_bwd_dkv_bf16[1] = dummy;
    st.cu.cuLaunchKernel = mock_launch;

    const RtJagDtype bf16 = RT_JAG_DT_BF16;
    const RtJagDtype e4m3 = RT_JAG_DT_E4M3;
    const RtJagAttnMode mode = RT_JAG_ATTN_SOFTMAX_FULL;

    /* Quant/dequant: INT64_MAX must not overflow (n + 2047); 2048 * 2^32 must clamp to 16384, not wrap to 1. */
    g_launches = 0; g_last_gx = 0;
    CHECK(rt_cuda_jag_fp8_quant_bf16(&st, &js, e4m3, 1, 2, INT64_MAX, 1.0f) == CUDA_SUCCESS);
    CHECK(g_launches == 1 && g_last_gx == 16384u);
    CHECK(rt_cuda_jag_fp8_quant_bf16(&st, &js, e4m3, 1, 2, (int64_t)2048 * ((int64_t)1 << 32), 1.0f) == CUDA_SUCCESS);
    CHECK(g_launches == 2 && g_last_gx == 16384u);
    CHECK(rt_cuda_jag_fp8_dequant_bf16(&st, &js, e4m3, 1, 2, INT64_MAX, 1.0f) == CUDA_SUCCESS);
    CHECK(g_launches == 3 && g_last_gx == 16384u);
    CHECK(rt_cuda_jag_fp8_dequant_bf16(&st, &js, e4m3, 1, 2, (int64_t)2048 * ((int64_t)1 << 32), 1.0f) == CUDA_SUCCESS);
    CHECK(g_launches == 4 && g_last_gx == 16384u);

    /* Dense BMM: N / max_L near INT64_MAX must reject cleanly without signed overflow UB. */
    g_launches = 0;
    CHECK(rt_cuda_jag_dense_bmm(&st, &js, bf16, bf16, false, false, 1, 2, 3, 4,
        1, 64, 64, 64, INT64_MAX, 1.0f, 1.0f) == RT_JAG_CUDA_EINVAL);
    CHECK(rt_cuda_jag_dense_bmm(&st, &js, bf16, bf16, false, false, 1, 2, 3, 4,
        1, 64, INT64_MAX, 64, 64, 1.0f, 1.0f) == RT_JAG_CUDA_EINVAL);
    CHECK(g_launches == 0);

    /* Jagged BMM: N / K near INT64_MAX and negative total_L must reject cleanly. */
    CHECK(rt_cuda_jag_jagged_bmm(&st, &js, bf16, bf16, bf16, 1, 2, 3, 4,
        1, 64, 64, INT64_MAX, 1.0f, 1.0f) == RT_JAG_CUDA_EINVAL);
    CHECK(rt_cuda_jag_jagged_bmm(&st, &js, bf16, bf16, bf16, 1, 2, 3, 4,
        1, 64, INT64_MAX, 64, 1.0f, 1.0f) == RT_JAG_CUDA_EINVAL);
    CHECK(rt_cuda_jag_jagged_bmm(&st, &js, bf16, bf16, bf16, 1, 2, 3, 4,
        1, -1, 64, 64, 1.0f, 1.0f) == RT_JAG_CUDA_EINVAL);
    CHECK(g_launches == 0);

    /* Attention fwd: max_q near INT64_MAX and negative total_k must reject cleanly. */
    CHECK(rt_cuda_jag_attn_fwd(&st, &js, bf16, bf16, 64, 1, 2, 3, 4, 5, 6, 0,
        1, 64, 64, INT64_MAX, 1, 1, 1.0f, 1.0f, mode) == RT_JAG_CUDA_EINVAL);
    CHECK(rt_cuda_jag_attn_fwd(&st, &js, bf16, bf16, 64, 1, 2, 3, 4, 5, 6, 0,
        1, 64, -1, 64, 1, 1, 1.0f, 1.0f, mode) == RT_JAG_CUDA_EINVAL);
    CHECK(g_launches == 0);

    /* Attention bwd: max_q / max_k near INT64_MAX and oversized kvt must reject BEFORE any kernel launches. */
    CHECK(rt_cuda_jag_attn_bwd(&st, &js, false, 64, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
        1, 64, 64, INT64_MAX, 64, 1, 1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, mode) == RT_JAG_CUDA_EINVAL);
    CHECK(rt_cuda_jag_attn_bwd(&st, &js, false, 64, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
        1, 64, 64, 64, INT64_MAX, 1, 1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, mode) == RT_JAG_CUDA_EINVAL);
    CHECK(rt_cuda_jag_attn_bwd(&st, &js, false, 64, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
        1, 64, 64, 64, (int64_t)65536 * 64, 1, 1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, mode) == RT_JAG_CUDA_EINVAL);
    CHECK(g_launches == 0);
}

int main(void) {
    CHECK(rt_cuda_jag_dim_idx(32) == 0);
    CHECK(rt_cuda_jag_dim_idx(64) == 1);
    CHECK(rt_cuda_jag_dim_idx(128) == 2);
    CHECK(rt_cuda_jag_dim_idx(96) == -1);
    CHECK(rt_cuda_jag_dim_idx(0) == -1);

    CHECK(strstr(RT_CUDA_JAG_BMM_ATTN_SM80_PTX,
        ".entry alien_jag_attn_fwd_bf16_bf16_d128_sm_80(") != NULL);
    CHECK(strstr(RT_CUDA_JAG_BMM_ATTN_SM80_PTX,
        ".entry alien_jag_attn_bwd_dq_bf16_bf16_bf16_d128_sm_80(") != NULL);
    CHECK(strstr(RT_CUDA_JAG_BMM_ATTN_SM80_PTX,
        ".entry alien_jag_attn_bwd_dkv_bf16_bf16_bf16_d128_sm_80(") != NULL);
    CHECK(strstr(RT_CUDA_JAG_BMM_ATTN_SM80_PTX,
        ".entry alien_jag_dense_bmm_bf16_bf16_ty0_b0_none_sm_80(") != NULL);
    CHECK(strstr(RT_CUDA_JAG_BMM_ATTN_SM89_PTX,
        ".entry alien_fp8_quant_e4m3_bf16_sm_89(") != NULL);

    static RtState st;
    RtJagBmmAttnState uninitialized = {0};
    const RtJagBmmAttnState initialized = {.initialized = true};
    CHECK(!rt_cuda_jag_bmm_attn_init(NULL, &uninitialized, NULL, 0));
    CHECK(!rt_cuda_jag_bmm_attn_init(&st, &uninitialized, NULL, 0));
    st.is_cuda = true;
    st.cu.loaded = true;
    CHECK(!rt_cuda_jag_bmm_attn_init(&st, NULL, NULL, 0));
    check_launch_guards(NULL, &initialized);
    check_launch_guards(&st, NULL);
    check_launch_guards(&st, &uninitialized);
    check_dense_bmm_empty_k();
    check_overflow_and_grid_guards();

    puts("PASS: jagged BMM and attention host checks");
    return EXIT_SUCCESS;
}
