// WERSJA BAZOWA

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>

static double gtod_ref_time_sec = 0.0;

double ge_flop(int SIZE)
{
    double n = (double)SIZE;
    return (n - 1.0) * n * (2.0 * n - 1.0) / 2.0;
}

/* Adapted from the bl2_clock() routine in the BLIS library */
double dclock()
{
    double the_time, norm_sec;
    struct timeval tv;
    gettimeofday(&tv, NULL);
    if (gtod_ref_time_sec == 0.0)
        gtod_ref_time_sec = (double)tv.tv_sec;
    norm_sec = (double)tv.tv_sec - gtod_ref_time_sec;
    the_time = norm_sec + tv.tv_usec * 1.0e-6;
    return the_time;
}

int ge(double **A, int SIZE)
{
    int i, j, k;
    for (k = 0; k < SIZE; k++)
    {
        for (i = k + 1; i < SIZE; i++)
        {
            for (j = k + 1; j < SIZE; j++)
            {
                A[i][j] = A[i][j] - A[k][j] * (A[i][k] / A[k][k]);
            }
        }
    }
    return 0;
}

int main(int argc, const char *argv[])
{
    if (argc < 2)
    {
        printf("Uzycie: %s <rozmiar_macierzy>\n", argv[0]);
        return 1;
    }

    int i, j, k, iret;
    double dtime;
    int SIZE = atoi(argv[1]);

    // Prawie optymalna dynamiczna alokacja macierzy:
    // 1. Alokujemy jeden ciągły blok na wszystkie dane
    double *data = (double *)malloc(SIZE * SIZE * sizeof(double));

    // 2. Alokujemy tablicę wskaźników dla wierszy
    double **matrix = (double **)malloc(SIZE * sizeof(double *));

    // 3. Ustawiamy wskaźniki na odpowiednie miejsca w ciągłym bloku
    for (int x = 0; x < SIZE; x++)
    {
        matrix[x] = data + x * SIZE;
    }

    srand(1);
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            matrix[i][j] = rand();
        }
    }

    printf("call GE\n");
    dtime = dclock();
    iret = ge(matrix, SIZE);
    dtime = dclock() - dtime;

    printf("Time: %le \n", dtime);
    printf("FLOP: %le \n", ge_flop(SIZE));
    printf("GFLOP/s: %le \n", ge_flop(SIZE) / dtime / 1.0e9);

    double check = 0.0;
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            check = check + matrix[i][j];
        }
    }
    printf("Check: %le \n", check);
    fflush(stdout);

    // Zwalnianie zaalokowanej pamięci (zapobiega wyciekom)
    free(matrix[0]); // Zwalnia główny, ciągły blok danych
    free(matrix);    // Zwalnia tablicę wskaźników

    return iret;
}