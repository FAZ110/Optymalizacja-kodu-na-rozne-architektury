#include "common.h"

static void update_kernel(int m, int n,
                          double *restrict C, int ldc,
                          const double *restrict pivot_row,
                          const double *restrict mult)
{
    int i, j;

    for (i = 0; i + 4 <= m; i += 4)
    {
        double *c0 = C + (size_t)i * ldc;
        double *c1 = C + (size_t)(i + 1) * ldc;
        double *c2 = C + (size_t)(i + 2) * ldc;
        double *c3 = C + (size_t)(i + 3) * ldc;
        const __m256d m0 = _mm256_set1_pd(mult[i]);
        const __m256d m1 = _mm256_set1_pd(mult[i + 1]);
        const __m256d m2 = _mm256_set1_pd(mult[i + 2]);
        const __m256d m3 = _mm256_set1_pd(mult[i + 3]);

        for (j = 0; j + NR <= n; j += NR)
        {
            __m256d p0 = _mm256_loadu_pd(pivot_row + j);
            __m256d p4 = _mm256_loadu_pd(pivot_row + j + 4);

            __m256d r00 = _mm256_loadu_pd(c0 + j);
            __m256d r04 = _mm256_loadu_pd(c0 + j + 4);
            __m256d r10 = _mm256_loadu_pd(c1 + j);
            __m256d r14 = _mm256_loadu_pd(c1 + j + 4);
            __m256d r20 = _mm256_loadu_pd(c2 + j);
            __m256d r24 = _mm256_loadu_pd(c2 + j + 4);
            __m256d r30 = _mm256_loadu_pd(c3 + j);
            __m256d r34 = _mm256_loadu_pd(c3 + j + 4);

            r00 = _mm256_fnmadd_pd(p0, m0, r00);
            r04 = _mm256_fnmadd_pd(p4, m0, r04);
            r10 = _mm256_fnmadd_pd(p0, m1, r10);
            r14 = _mm256_fnmadd_pd(p4, m1, r14);
            r20 = _mm256_fnmadd_pd(p0, m2, r20);
            r24 = _mm256_fnmadd_pd(p4, m2, r24);
            r30 = _mm256_fnmadd_pd(p0, m3, r30);
            r34 = _mm256_fnmadd_pd(p4, m3, r34);

            _mm256_storeu_pd(c0 + j, r00);
            _mm256_storeu_pd(c0 + j + 4, r04);
            _mm256_storeu_pd(c1 + j, r10);
            _mm256_storeu_pd(c1 + j + 4, r14);
            _mm256_storeu_pd(c2 + j, r20);
            _mm256_storeu_pd(c2 + j + 4, r24);
            _mm256_storeu_pd(c3 + j, r30);
            _mm256_storeu_pd(c3 + j + 4, r34);
        }
        for (; j < n; j++)
        {
            c0[j] -= mult[i] * pivot_row[j];
            c1[j] -= mult[i + 1] * pivot_row[j];
            c2[j] -= mult[i + 2] * pivot_row[j];
            c3[j] -= mult[i + 3] * pivot_row[j];
        }
    }
    for (; i + 2 <= m; i += 2)
    {
        double *c0 = C + (size_t)i * ldc;
        double *c1 = C + (size_t)(i + 1) * ldc;
        const __m256d m0 = _mm256_set1_pd(mult[i]);
        const __m256d m1 = _mm256_set1_pd(mult[i + 1]);
        for (j = 0; j + NR <= n; j += NR)
        {
            __m256d p0 = _mm256_loadu_pd(pivot_row + j);
            __m256d p4 = _mm256_loadu_pd(pivot_row + j + 4);
            __m256d r00 = _mm256_loadu_pd(c0 + j);
            __m256d r04 = _mm256_loadu_pd(c0 + j + 4);
            __m256d r10 = _mm256_loadu_pd(c1 + j);
            __m256d r14 = _mm256_loadu_pd(c1 + j + 4);
            r00 = _mm256_fnmadd_pd(p0, m0, r00);
            r04 = _mm256_fnmadd_pd(p4, m0, r04);
            r10 = _mm256_fnmadd_pd(p0, m1, r10);
            r14 = _mm256_fnmadd_pd(p4, m1, r14);
            _mm256_storeu_pd(c0 + j, r00);
            _mm256_storeu_pd(c0 + j + 4, r04);
            _mm256_storeu_pd(c1 + j, r10);
            _mm256_storeu_pd(c1 + j + 4, r14);
        }
        for (; j < n; j++)
        {
            c0[j] -= mult[i] * pivot_row[j];
            c1[j] -= mult[i + 1] * pivot_row[j];
        }
    }
    if (i < m)
    {
        double *c = C + (size_t)i * ldc;
        const __m256d mi = _mm256_set1_pd(mult[i]);
        for (j = 0; j + NR <= n; j += NR)
        {
            __m256d p0 = _mm256_loadu_pd(pivot_row + j);
            __m256d p4 = _mm256_loadu_pd(pivot_row + j + 4);
            __m256d r0 = _mm256_loadu_pd(c + j);
            __m256d r4 = _mm256_loadu_pd(c + j + 4);
            r0 = _mm256_fnmadd_pd(p0, mi, r0);
            r4 = _mm256_fnmadd_pd(p4, mi, r4);
            _mm256_storeu_pd(c + j, r0);
            _mm256_storeu_pd(c + j + 4, r4);
        }
        for (; j < n; j++)
            c[j] -= mult[i] * pivot_row[j];
    }
}

void ge_opt(double *A, double *b, int n)
{
    double pivot_buf[NC] __attribute__((aligned(64)));
    double mult_buf[MC] __attribute__((aligned(64)));

    for (int k = 0; k < n - 1; k++)
    {

        int piv_row = k;
        double piv_val = fabs(A[IDX(k, k, n)]);
        for (int i = k + 1; i < n; i++)
        {
            double v = fabs(A[IDX(i, k, n)]);
            if (v > piv_val)
            {
                piv_val = v;
                piv_row = i;
            }
        }
        if (piv_row != k)
        {
            double *rk = A + IDX(k, 0, n);
            double *rp = A + IDX(piv_row, 0, n);
            int j = 0;
            for (; j + 4 <= n; j += 4)
            {
                __m256d vk = _mm256_loadu_pd(rk + j);
                __m256d vp = _mm256_loadu_pd(rp + j);
                _mm256_storeu_pd(rk + j, vp);
                _mm256_storeu_pd(rp + j, vk);
            }
            for (; j < n; j++)
            {
                double t = rk[j];
                rk[j] = rp[j];
                rp[j] = t;
            }
            double t = b[k];
            b[k] = b[piv_row];
            b[piv_row] = t;
        }

        double inv_piv = 1.0 / A[IDX(k, k, n)];

        for (int jj = k + 1; jj < n; jj += NC)
        {
            int jb = MIN(NC, n - jj);
            memcpy(pivot_buf, A + IDX(k, jj, n), (size_t)jb * sizeof(double));

            for (int ii = k + 1; ii < n; ii += MC)
            {
                int ib = MIN(MC, n - ii);
                for (int i = 0; i < ib; i++)
                    mult_buf[i] = A[IDX(ii + i, k, n)] * inv_piv;
                update_kernel(ib, jb, A + IDX(ii, jj, n), n, pivot_buf, mult_buf);
            }
        }

        for (int i = k + 1; i < n; i++)
        {
            double f = A[IDX(i, k, n)] * inv_piv;
            A[IDX(i, k, n)] = f;
            b[i] -= f * b[k];
        }
    }
}
