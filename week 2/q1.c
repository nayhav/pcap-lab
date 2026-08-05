#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int m, n;

    printf("Enter number of rows and columns: ");
    scanf("%d %d", &m, &n);

    int A[m][n], B[m][n], C[m][n];

    printf("Enter Matrix A:\n");
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &A[i][j]);

    printf("Enter Matrix B:\n");
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &B[i][j]);

    double start = omp_get_wtime();

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];

    double serialTime = omp_get_wtime() - start;

    start = omp_get_wtime();

    #pragma omp parallel for
    for (int i = 0; i < m; i++) {
        int id = omp_get_thread_num();

        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];

        printf("Row %d processed by Thread %d\n", i, id);
    }

    double parallelTime = omp_get_wtime() - start;

    printf("\nResult Matrix:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", C[i][j]);
        printf("\n");
    }

    printf("\nSerial Time   : %f seconds\n", serialTime);
    printf("Parallel Time : %f seconds\n", parallelTime);

    return 0;
}