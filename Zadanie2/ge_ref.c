#include "common.h"

__attribute__((target("no-avx,no-avx2,no-fma")))
void ge_ref(double *A, double *b, int n) {
    for (int k = 0; k < n - 1; k++) {
        /* partial pivot: find max in column k */
        int    piv_row = k;
        double piv_val = fabs(A[IDX(k, k, n)]);
        for (int i = k + 1; i < n; i++) {
            double v = fabs(A[IDX(i, k, n)]);
            if (v > piv_val) { piv_val = v; piv_row = i; }
        }
        /* swap rows k and piv_row */
        if (piv_row != k) {
            double *rk = A + IDX(k,       0, n);
            double *rp = A + IDX(piv_row, 0, n);
            for (int j = 0; j < n; j++) {
                double t = rk[j]; rk[j] = rp[j]; rp[j] = t;
            }
            double t = b[k]; b[k] = b[piv_row]; b[piv_row] = t;
        }
        /* elimination */
        double inv_piv = 1.0 / A[IDX(k, k, n)];
        for (int i = k + 1; i < n; i++) {
            double f = A[IDX(i, k, n)] * inv_piv;
            A[IDX(i, k, n)] = 0.0;
            for (int j = k + 1; j < n; j++)
                A[IDX(i, j, n)] -= f * A[IDX(k, j, n)];
            b[i] -= f * b[k];
        }
    }
}

void back_sub(const double *A, const double *b, double *x, int n) {
    for (int i = n - 1; i >= 0; i--) {
        double s = b[i];
        for (int j = i + 1; j < n; j++)
            s -= A[IDX(i, j, n)] * x[j];
        x[i] = s / A[IDX(i, i, n)];
    }
}
