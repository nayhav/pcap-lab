#include <stdio.h>
#include <omp.h>

int main() {
    int m, n;

    printf("Enter number of rows and columns: ");
    scanf("%d %d", &m, &n);

    int A[m][n], B[m][n], D[m][n];

    printf("Enter Matrix A:\n");

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &A[i][j]);

    #pragma omp parallel for
    for (int i = 0; i < m; i++) {

        for (int j = 0; j < n; j++) {

            if (i == 0 || i == m - 1 || j == 0 || j == n - 1)
                B[i][j] = A[i][j];
            else
                B[i][j] = ~A[i][j];

            if (i == j)
                D[i][j] = A[i][j];
            else if (i > j)
                D[i][j] = A[i][j - 1];
            else
                D[i][j] = A[i][j];
        }

        printf("Row %d processed by Thread %d\n", i, omp_get_thread_num());
    }

    printf("\nMatrix A:\n");

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", A[i][j]);
        printf("\n");
    }

    printf("\nMatrix B:\n");

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", B[i][j]);
        printf("\n");
    }

    printf("\nMatrix D:\n");

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", D[i][j]);
        printf("\n");
    }

    return 0;
}