#include <stdio.h>
#include <omp.h>

int main() {
    int n;

    printf("Enter vector size: ");
    scanf("%d", &n);

    int A[n], B[n], add[n], sub[n], mul[n];

    printf("Enter first vector:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &A[i]);

    printf("Enter second vector:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &B[i]);

    double start = omp_get_wtime();

    #pragma omp parallel
    {
        #pragma omp single
        {
            #pragma omp task
            {
                for (int i = 0; i < n; i++)
                    add[i] = A[i] + B[i];
            }

            #pragma omp task
            {
                for (int i = 0; i < n; i++)
                    sub[i] = A[i] - B[i];
            }

            #pragma omp task
            {
                for (int i = 0; i < n; i++)
                    mul[i] = A[i] * B[i];
            }

            #pragma omp taskwait
        }
    }

    double end = omp_get_wtime();

    printf("\nAddition:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", add[i]);

    printf("\n\nSubtraction:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", sub[i]);

    printf("\n\nMultiplication:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", mul[i]);

    printf("\n\nExecution Time: %f seconds\n", end - start);

    return 0;
}