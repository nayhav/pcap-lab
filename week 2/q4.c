#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int m, n;

    printf("Enter number of rows and columns: ");
    scanf("%d %d", &m, &n);

    int A[m][n], x[n], y[m];

    printf("Enter the matrix:\n");
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &A[i][j]);

    printf("Enter the vector:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &x[i]);

    double start = omp_get_wtime();

    #pragma omp parallel for
    for (int i = 0; i < m; i++) {
        y[i] = 0;
        for (int j = 0; j < n; j++)
            y[i] += A[i][j] * x[j];

        printf("Row %d computed by Thread %d\n", i, omp_get_thread_num());
    }

    double end = omp_get_wtime();

    printf("\nResult Vector:\n");
    for (int i = 0; i < m; i++)
        printf("%d ", y[i]);

    printf("\n\nExecution Time: %f seconds\n", end - start);

    return 0;
}