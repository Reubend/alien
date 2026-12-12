#define _GNU_SOURCE
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rt_device_abi.h"

typedef CUstream cudaStream_t;

#define ncclInvalidArgument 4

static size_t mock_dtype_size(ncclDataType_t dt) {
    switch (dt) {
        case 0: case 1: return 1; /* int8, uint8 */
        case 2: case 3: return 4; /* int32, uint32 */
        case 4: case 5: return 8; /* int64, uint64 */
        case 6: return 2;         /* float16 */
        case 7: return 4;         /* float32 */
        case 8: return 8;         /* float64 */
        case 9: return 2;         /* bfloat16 */
        default: return 0;
    }
}

static float mock_f16_to_f32(uint16_t h) {
    uint32_t sign = ((uint32_t)h & 0x8000u) << 16;
    uint32_t exp = ((uint32_t)h >> 10) & 0x1fu;
    uint32_t mant = (uint32_t)h & 0x03ffu;
    uint32_t u;
    if (exp == 0x1fu) {
        if (mant == 0u) {
            u = sign | 0x7f800000u;
        } else {
            u = sign | 0x7fc00000u | (mant << 13);
        }
    } else if (exp == 0u) {
        if (mant == 0u) {
            u = sign;
        } else {
            uint32_t f32_exp = 113u;
            while ((mant & 0x0400u) == 0u) {
                mant <<= 1;
                f32_exp--;
            }
            mant &= 0x03ffu;
            u = sign | (f32_exp << 23) | (mant << 13);
        }
    } else {
        u = sign | ((exp + 112u) << 23) | (mant << 13);
    }
    float out;
    memcpy(&out, &u, sizeof(out));
    return out;
}

static uint16_t mock_f32_to_f16(float f) {
    uint32_t u;
    memcpy(&u, &f, sizeof(u));
    uint16_t sign16 = (uint16_t)((u >> 16) & 0x8000u);
    uint32_t exp32 = (u >> 23) & 0xffu;
    uint32_t mant23 = u & 0x7fffffu;
    if (exp32 == 0xffu) {
        if (mant23 == 0u) {
            return (uint16_t)(sign16 | 0x7c00u);
        }
        return (uint16_t)(sign16 | 0x7e00u | (uint16_t)(mant23 >> 13));
    }
    if (exp32 == 0u) {
        return sign16;
    }
    int32_t e = (int32_t)exp32 - 127;
    if (e > 15) {
        return (uint16_t)(sign16 | 0x7c00u);
    }
    if (e < -25) {
        return sign16;
    }
    uint32_t sig24 = 0x00800000u | mant23;
    if (e >= -14) {
        uint32_t q = sig24 >> 13;
        uint32_t rem = sig24 & 0x1fffu;
        if (rem > 0x1000u || (rem == 0x1000u && (q & 1u) != 0u)) {
            q++;
        }
        if (q == 2048u) {
            e++;
            if (e > 15) {
                return (uint16_t)(sign16 | 0x7c00u);
            }
            return (uint16_t)(sign16 | ((uint16_t)(e + 15) << 10));
        }
        return (uint16_t)(sign16 | ((uint16_t)(e + 15) << 10) | (uint16_t)(q & 0x03ffu));
    } else {
        uint32_t shift = (uint32_t)(-1 - e);
        uint32_t q = sig24 >> shift;
        uint32_t half = 1u << (shift - 1u);
        uint32_t rem = sig24 & ((1u << shift) - 1u);
        if (rem > half || (rem == half && (q & 1u) != 0u)) {
            q++;
        }
        return (uint16_t)(sign16 | (uint16_t)q);
    }
}

static float mock_bf16_to_f32(uint16_t b) {
    uint32_t u = (uint32_t)b << 16;
    float out;
    memcpy(&out, &u, sizeof(out));
    return out;
}

static uint16_t mock_f32_to_bf16(float f) {
    uint32_t u;
    memcpy(&u, &f, sizeof(u));
    if ((u & 0x7fffffffu) > 0x7f800000u) {
        return (uint16_t)((u >> 16) | 0x0040u);
    }
    uint32_t lsb = (u >> 16) & 1u;
    uint32_t rounding_bias = 0x7fffu + lsb;
    return (uint16_t)((u + rounding_bias) >> 16);
}

static void mock_reduce_f16_bf16(const uint16_t *sb, uint16_t *rb, size_t count,
                                 ncclDataType_t datatype, ncclRedOp_t op, int nranks) {
    if (nranks < 1) nranks = 1;
    for (size_t i = 0; i < count; ++i) {
        float v = (datatype == 6) ? mock_f16_to_f32(sb[i]) : mock_bf16_to_f32(sb[i]);
        float acc = 0.0f;
        if (op == 0) { /* ncclSum */
            for (int r = 0; r < nranks; ++r) acc += v;
        } else if (op == 4) { /* ncclAvg */
            for (int r = 0; r < nranks; ++r) acc += v;
            acc /= (float)nranks;
        } else {
            acc = v;
        }
        rb[i] = (datatype == 6) ? mock_f32_to_f16(acc) : mock_f32_to_bf16(acc);
    }
}

static void mock_log(const char *msg) {
    const char *path = getenv("ALIEN_ML_MOCK_NCCL_LOG");
    if (!path || path[0] == '\0') return;
    int fd = open(path, O_WRONLY | O_CREAT | O_APPEND | O_NOFOLLOW | O_CLOEXEC, 0600);
    if (fd < 0) return;
    size_t len = strlen(msg);
    if (len > 0) {
        ssize_t r1 = write(fd, msg, len);
        (void)r1;
    }
    ssize_t r2 = write(fd, "\n", 1);
    (void)r2;
    close(fd);
}

typedef struct ncclComm {
    int nranks;
    int rank;
} MockComm;

ncclResult_t ncclGetUniqueId(ncclUniqueId *uniqueId) {
    if (uniqueId) {
        memset(uniqueId, 0, sizeof(*uniqueId));
        memcpy(uniqueId->internal, "MOCK_NCCL_UID", 13);
    }
    mock_log("ncclGetUniqueId");
    return ncclSuccess;
}

ncclResult_t ncclCommInitRank(ncclComm_t *comm, int nranks, ncclUniqueId commId, int rank) {
    (void)commId;
    if (nranks <= 0 || rank < 0 || rank >= nranks) return ncclInvalidArgument;
    MockComm *mc = (MockComm *)calloc(1, sizeof(MockComm));
    if (!mc) return 1;
    mc->nranks = nranks;
    mc->rank = rank;
    if (comm) *comm = (ncclComm_t)mc;
    char buf[128];
    snprintf(buf, sizeof(buf), "ncclCommInitRank nranks=%d rank=%d", nranks, rank);
    mock_log(buf);
    return ncclSuccess;
}

ncclResult_t ncclAllReduce(const void *sendbuff, void *recvbuff, size_t count,
                           ncclDataType_t datatype, ncclRedOp_t op, ncclComm_t comm, cudaStream_t stream) {
    (void)stream;
    MockComm *mc = (MockComm *)comm;
    int nranks = (mc && mc->nranks > 0) ? mc->nranks : 1;
    size_t es = mock_dtype_size(datatype);
    size_t nbytes = 0;
    if (es == 0 || __builtin_mul_overflow(count, es, &nbytes)) return ncclInvalidArgument;
    if (sendbuff && recvbuff && nbytes > 0) {
        const char *sum_f32 = getenv("ALIEN_ML_MOCK_NCCL_SUM_F32");
        if ((datatype == 6 || datatype == 9) && (op == 0 || op == 4)) {
            mock_reduce_f16_bf16((const uint16_t *)sendbuff, (uint16_t *)recvbuff, count, datatype, op, nranks);
        } else if (datatype == 7 && op == 0 && sum_f32 && strcmp(sum_f32, "1") == 0) {
            const float *sf = (const float *)sendbuff;
            float *rf = (float *)recvbuff;
            for (size_t i = 0; i < count; ++i) rf[i] = sf[i] * (float)nranks;
        } else if (sendbuff != recvbuff) {
            memmove(recvbuff, sendbuff, nbytes);
        }
    }
    char buf[160];
    const char *log_ptrs = getenv("ALIEN_ML_MOCK_NCCL_LOG_PTRS");
    if (log_ptrs && strcmp(log_ptrs, "1") == 0) {
        snprintf(buf, sizeof(buf), "ncclAllReduce count=%zu datatype=%d op=%d send=0x%llx recv=0x%llx",
                 count, datatype, op,
                 (unsigned long long)(uintptr_t)sendbuff, (unsigned long long)(uintptr_t)recvbuff);
    } else {
        snprintf(buf, sizeof(buf), "ncclAllReduce count=%zu datatype=%d op=%d", count, datatype, op);
    }
    mock_log(buf);
    return ncclSuccess;
}

ncclResult_t ncclAllGather(const void *sendbuff, void *recvbuff, size_t sendcount,
                           ncclDataType_t datatype, ncclComm_t comm, cudaStream_t stream) {
    (void)stream;
    MockComm *mc = (MockComm *)comm;
    int nranks = mc ? mc->nranks : 1;
    if (nranks <= 0) return ncclInvalidArgument;
    size_t es = mock_dtype_size(datatype);
    size_t chunk_bytes = 0, total_bytes = 0;
    if (es == 0 || __builtin_mul_overflow(sendcount, es, &chunk_bytes) ||
        __builtin_mul_overflow((size_t)nranks, chunk_bytes, &total_bytes)) {
        return ncclInvalidArgument;
    }
    if (sendbuff && recvbuff && chunk_bytes > 0) {
        for (int r = nranks - 1; r >= 0; --r) {
            memmove((uint8_t *)recvbuff + (size_t)r * chunk_bytes, sendbuff, chunk_bytes);
        }
    }
    char buf[128];
    snprintf(buf, sizeof(buf), "ncclAllGather sendcount=%zu datatype=%d", sendcount, datatype);
    mock_log(buf);
    return ncclSuccess;
}

ncclResult_t ncclReduceScatter(const void *sendbuff, void *recvbuff, size_t recvcount,
                               ncclDataType_t datatype, ncclRedOp_t op, ncclComm_t comm, cudaStream_t stream) {
    (void)stream;
    MockComm *mc = (MockComm *)comm;
    int nranks = (mc && mc->nranks > 0) ? mc->nranks : 1;
    int rank = (mc && mc->rank >= 0 && mc->rank < nranks) ? mc->rank : 0;
    size_t es = mock_dtype_size(datatype);
    size_t nbytes = 0;
    if (es == 0 || __builtin_mul_overflow(recvcount, es, &nbytes)) return ncclInvalidArgument;
    if (sendbuff && recvbuff && nbytes > 0) {
        const uint8_t *src = (const uint8_t *)sendbuff + (size_t)rank * nbytes;
        if ((datatype == 6 || datatype == 9) && (op == 0 || op == 4)) {
            mock_reduce_f16_bf16((const uint16_t *)src, (uint16_t *)recvbuff, recvcount, datatype, op, nranks);
        } else if (src != (const uint8_t *)recvbuff) {
            memmove(recvbuff, src, nbytes);
        }
    }
    char buf[128];
    snprintf(buf, sizeof(buf), "ncclReduceScatter recvcount=%zu datatype=%d op=%d", recvcount, datatype, op);
    mock_log(buf);
    return ncclSuccess;
}

ncclResult_t ncclBroadcast(const void *sendbuff, void *recvbuff, size_t count,
                           ncclDataType_t datatype, int root, ncclComm_t comm, cudaStream_t stream) {
    (void)comm;
    (void)stream;
    size_t es = mock_dtype_size(datatype);
    size_t nbytes = 0;
    if (es == 0 || __builtin_mul_overflow(count, es, &nbytes)) return ncclInvalidArgument;
    if (sendbuff && recvbuff && sendbuff != recvbuff && nbytes > 0) {
        memmove(recvbuff, sendbuff, nbytes);
    }
    char buf[128];
    snprintf(buf, sizeof(buf), "ncclBroadcast count=%zu datatype=%d root=%d", count, datatype, root);
    mock_log(buf);
    return ncclSuccess;
}

ncclResult_t ncclGroupStart(void) {
    mock_log("ncclGroupStart");
    return ncclSuccess;
}

ncclResult_t ncclGroupEnd(void) {
    mock_log("ncclGroupEnd");
    return ncclSuccess;
}

ncclResult_t ncclSend(const void *sendbuff, size_t count, ncclDataType_t datatype,
                      int peer, ncclComm_t comm, cudaStream_t stream) {
    (void)stream;
    MockComm *mc = (MockComm *)comm;
    if (!mc || peer < 0 || peer >= mc->nranks) return ncclInvalidArgument;
    size_t es = mock_dtype_size(datatype);
    size_t nbytes = 0;
    if (es == 0 || __builtin_mul_overflow(count, es, &nbytes)) return ncclInvalidArgument;
    unsigned int first_byte = (sendbuff && nbytes > 0) ? (unsigned int)((const uint8_t *)sendbuff)[0] : 0u;
    char buf[128];
    snprintf(buf, sizeof(buf), "ncclSend count=%zu datatype=%d peer=%d first=%02x",
             count, datatype, peer, first_byte);
    mock_log(buf);
    return ncclSuccess;
}

ncclResult_t ncclRecv(void *recvbuff, size_t count, ncclDataType_t datatype,
                      int peer, ncclComm_t comm, cudaStream_t stream) {
    (void)stream;
    MockComm *mc = (MockComm *)comm;
    if (!mc || peer < 0 || peer >= mc->nranks) return ncclInvalidArgument;
    size_t es = mock_dtype_size(datatype);
    size_t nbytes = 0;
    if (es == 0 || __builtin_mul_overflow(count, es, &nbytes)) return ncclInvalidArgument;
    if (recvbuff && nbytes > 0) memset(recvbuff, (int)(0xA0u + (unsigned int)(peer & 0x1f)), nbytes);
    char buf[128];
    snprintf(buf, sizeof(buf), "ncclRecv count=%zu datatype=%d peer=%d", count, datatype, peer);
    mock_log(buf);
    return ncclSuccess;
}

ncclResult_t ncclCommGetAsyncError(ncclComm_t comm, ncclResult_t *asyncError) {
    (void)comm;
    if (asyncError) *asyncError = ncclSuccess;
    return ncclSuccess;
}

ncclResult_t ncclCommAbort(ncclComm_t comm) {
    mock_log("ncclCommAbort");
    free(comm);
    return ncclSuccess;
}

ncclResult_t ncclCommDestroy(ncclComm_t comm) {
    mock_log("ncclCommDestroy");
    free(comm);
    return ncclSuccess;
}
