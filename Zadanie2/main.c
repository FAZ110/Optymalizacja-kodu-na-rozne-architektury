#include "common.h"

static int verify(int n)
{
    size_t nn = (size_t)n * n;
    double *A0 = alloc_mat(nn), *A1 = alloc_mat(nn);
    double *b0 = alloc_mat(n), *b1 = alloc_mat(n);
    double *x0 = alloc_mat(n), *x1 = alloc_mat(n);

    srand(42 + n);
    for (int i = 0; i < n; i++)
    {
        double rs = 0.0;
        for (int j = 0; j < n; j++)
        {
            double v = (double)rand() / RAND_MAX * 2.0 - 1.0;
            A0[IDX(i, j, n)] = v;
            rs += fabs(v);
        }
        A0[IDX(i, i, n)] = rs + 1.0;
        b0[i] = (double)rand() / RAND_MAX;
    }
    memcpy(A1, A0, nn * sizeof(double));
    memcpy(b1, b0, (size_t)n * sizeof(double));

    ge_ref(A0, b0, n);
    back_sub(A0, b0, x0, n);
    ge_opt(A1, b1, n);
    back_sub(A1, b1, x1, n);

    double max_diff = 0.0, max_abs = 0.0;
    for (int i = 0; i < n; i++)
    {
        max_diff = fmax(max_diff, fabs(x0[i] - x1[i]));
        max_abs = fmax(max_abs, fabs(x0[i]));
    }
    double rel = max_abs > 0.0 ? max_diff / max_abs : max_diff;
    int ok = (rel < 1e-10);
    printf("  n=%5d :  |dx|_inf = %.2e   rel = %.2e   [%s]\n",
           n, max_diff, rel, ok ? "PASS" : "FAIL");

    aligned_free(A0);
    aligned_free(A1);
    aligned_free(b0);
    aligned_free(b1);
    aligned_free(x0);
    aligned_free(x1);
    return ok;
}

static double bench(void (*fn)(double *, double *, int), int n, int runs)
{
    size_t nn = (size_t)n * n;
    double best = 1e30;
    for (int r = 0; r < runs; r++)
    {
        double *A = alloc_mat(nn);
        double *b = alloc_mat(n);
        srand(r + 1);
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
                A[IDX(i, j, n)] = (double)rand() / RAND_MAX;
            A[IDX(i, i, n)] += n;
            b[i] = (double)rand() / RAND_MAX;
        }
        double t0 = dclock();
        fn(A, b, n);
        double elapsed = dclock() - t0;
        if (elapsed < best)
            best = elapsed;
        aligned_free(A);
        aligned_free(b);
    }
    return best;
}

int main(void)
{
    puts("===================================================");
    puts(" Gaussian Elimination: Cache-Blocked + AVX2 FMA");
    puts("===================================================");
    puts(" CPU : Intel Core i7-1360P (13th gen, Raptor Lake)");
    puts(" SIMD: AVX2  |  4 doubles / __m256d");
    puts(" FMA : 2 units / P-core  =>  8 DP FLOPS / cycle");
    printf(" Blocking: MC=%d  NC=%d  NR=%d\n\n", MC, NC, NR);

    puts("--- Correctness (reference vs optimized) ---");
    int pass = 1;
    static const int tsz[] = {16, 32, 64, 100, 128, 256, 511, 512, 513};
    for (int i = 0; i < (int)(sizeof tsz / sizeof *tsz); i++)
        pass &= verify(tsz[i]);
    printf("=> %s\n\n", pass ? "ALL PASS" : "SOME FAILED");

    static const int sz[] = {256, 512, 1024, 2048};
    const double peak_gflops = 2.0 * 4.0 * 4.0;
    printf("%-6s  %-11s  %-11s  %-9s  %s\n",
           "  n", "ref GFLOPS", "opt GFLOPS", "speedup", "peak util");
    puts("--------------------------------------------------");
    for (int i = 0; i < 4; i++)
    {
        int n = sz[i];
        double flops = ge_flop_count(n);
        double t_ref = bench(ge_ref, n, 3);
        double t_opt = bench(ge_opt, n, 3);
        double gf_r = flops / t_ref / 1.0e9;
        double gf_o = flops / t_opt / 1.0e9;
        printf("n=%4d  %9.2f   %9.2f   %7.2fx   %5.1f%%\n",
               n, gf_r, gf_o, t_ref / t_opt, gf_o / peak_gflops * 100.0);
    }
    puts("");
    return pass ? 0 : 1;
}
