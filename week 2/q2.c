#include <stdio.h>
#include <omp.h>

int main() {
    int A[5][5], B[5][5];

    printf("Enter the 5x5 matrix:\n");

    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            scanf("%d", &A[i][j]);

    #pragma omp parallel for
    for (int i = 0; i < 5; i++) {
        int max = A[i][0];
        int min = A[i][0];

        for (int j = 1; j < 5; j++) {
            if (A[i][j] > max)
                max = A[i][j];
            if (A[i][j] < min)
                min = A[i][j];
        }

        for (int j = 0; j < 5; j++) {
            if (i == j)
                B[i][j] = 0;
            else if (i > j)
                B[i][j] = max;
            else
                B[i][j] = min;
        }

        printf("Row %d processed by Thread %d\n", i, omp_get_thread_num());
    }

    printf("\nMatrix A:\n");

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++)
            printf("%d ", A[i][j]);
        printf("\n");
    }

    printf("\nMatrix B:\n");

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++)
            printf("%d ", B[i][j]);
        printf("\n");
    }

    return 0;
}