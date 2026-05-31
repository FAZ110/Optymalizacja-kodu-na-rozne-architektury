#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <immintrin.h>

#ifdef _WIN32
#include <malloc.h>
#define aligned_malloc(align, sz) _aligned_malloc((sz), (align))
#define aligned_free(p) _aligned_free(p)
#else
static inline void *aligned_malloc(size_t align, size_t sz)
{
    void *p;
    posix_memalign(&p, align, sz);
    return p;
}
#define aligned_free(p) free(p)
#endif

/* ------------------------------------------------------------------ */
#define IDX(i, j, n) ((size_t)(i) * (n) + (j))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define MC 128 /* row block size    */
#define NC 512 /* column block size */
#define NR 8   /* kernel width: 2 x __m256d */

static inline double dclock(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1.0e-9;
}

static inline double ge_flop_count(int n)
{
    double nd = (double)n;
    return nd * (nd - 1.0) * (2.0 * nd - 1.0) / 3.0;
}

static inline double *alloc_mat(size_t n_elems)
{
    double *p = (double *)aligned_malloc(64, n_elems * sizeof(double));
    if (!p)
    {
        perror("aligned_malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

void ge_ref(double *A, double *b, int n);
void back_sub(const double *A, const double *b, double *x, int n);
void ge_opt(double *A, double *b, int n);
