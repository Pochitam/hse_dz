#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

void multMatrix(float** MatrixA, float** MatrixB, float** output, int n, int m, int k){
    for (int i=0; i<n; ++i){
        for (int j=0; j<k; ++j){
            float sum = 0;
            for (int l=0; l<m; ++l){
                sum += MatrixA[i][l]*MatrixB[l][j];
            }
            output[i][j] = sum;
        }
    }
} 

void randArr(float **matrix, int n, int m){
    for (int i=0; i<n; ++i){
        for (int j=0; j<m; ++j){
            matrix[i][j] = (rand())/(float)(RAND_MAX) + rand()%((int)3+1-1)+1;
        }
    }
}

void allocMemory(float **matrix, int n, int m){
    for (int i=0; i<n; ++i){
        matrix[i] = (float*)malloc(m*sizeof(float));
    }
}

void freeMemory(float** matrix, int n){
    for (int i=0; i<n; ++i){
        free(matrix[i]);
    }
}
void outp(float **matrix, int n, int k){
    for (int i=0; i<n; ++i){
        for (int j=0; j<k; ++j){
            printf("%f\t", matrix[i][j]);
        }
        printf("\n");
    }
}

int main(){
    srand(time(0));
    int n, m, k;
    printf("Введите n, m, k: ");
    scanf("%d %d %d", &n, &m, &k);
    float **matrixA = (float**)malloc(n*sizeof(float*));
    float **matrixB = (float**)malloc(m*sizeof(float*));
    float **output = (float**)malloc(n*sizeof(float*));
    allocMemory(matrixA, n, m);
    allocMemory(matrixB, m, k);
    allocMemory(output, n, k);
    printf("\n\n");
    randArr(matrixA, n, m); randArr(matrixB, m, k);
    printf("Матрица A:\n");
    outp(matrixA, n, m); printf("\n\n");
    printf("Матрица B:\n");
    outp(matrixB, m, k); printf("\n\n");
    multMatrix(matrixA, matrixB, output, n, m, k);
    printf("Матрица A*B:\n");
    outp(output, n, k);
    freeMemory(matrixA, n); freeMemory(matrixB, m); freeMemory(output, n);
    free(matrixA); free(matrixB); free(output);
    return 0;

}
