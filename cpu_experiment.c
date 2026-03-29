#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1024
#define ARR_SIZE 1048576

// 矩阵向量内积：平凡算法
void matrix_vec_naive(double *mat, double *vec, double *res, int n) {
    for (int col = 0; col < n; col++) {
        res[col] = 0.0;
        for (int row = 0; row < n; row++) {
            res[col] += mat[row * n + col] * vec[col];
        }
    }
}

// 矩阵向量内积：Cache优化算法
void matrix_vec_optimized(double *mat, double *vec, double *res, int n) {
    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            res[col] += mat[row * n + col] * vec[col];
        }
    }
}

// 数组求和：平凡算法
double sum_naive(double *arr, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum;
}

// 数组求和：超标量优化
double sum_superscalar(double *arr, int n) {
    double s1 = 0, s2 = 0;
    for (int i = 0; i < n; i += 2) {
        s1 += arr[i];
        if (i + 1 < n) s2 += arr[i + 1];
    }
    return s1 + s2;
}

int main() {
    double *mat = (double*)malloc(N * N * sizeof(double));
    double *vec = (double*)malloc(N * sizeof(double));
    double *res = (double*)malloc(N * sizeof(double));

    for (int i = 0; i < N * N; i++) mat[i] = 1.0;
    for (int i = 0; i < N; i++) vec[i] = 1.0;

    clock_t s1 = clock();
    matrix_vec_naive(mat, vec, res, N);
    clock_t e1 = clock();
    double t1 = (double)(e1 - s1) * 1000000 / CLOCKS_PER_SEC;

    for (int i = 0; i < N; i++) res[i] = 0.0;

    clock_t s2 = clock();
    matrix_vec_optimized(mat, vec, res, N);
    clock_t e2 = clock();
    double t2 = (double)(e2 - s2) * 1000000 / CLOCKS_PER_SEC;

    double *arr = (double*)malloc(ARR_SIZE * sizeof(double));
    for (int i = 0; i < ARR_SIZE; i++) arr[i] = 1.0;

    clock_t s3 = clock();
    sum_naive(arr, ARR_SIZE);
    clock_t e3 = clock();
    double t3 = (double)(e3 - s3) * 1000000 / CLOCKS_PER_SEC;

    clock_t s4 = clock();
    sum_superscalar(arr, ARR_SIZE);
    clock_t e4 = clock();
    double t4 = (double)(e4 - s4) * 1000000 / CLOCKS_PER_SEC;

    printf("===== CPU架构实验结果 =====\n");
    printf("矩阵大小：%d x %d\n", N, N);
    printf("矩阵平凡耗时：%.0f ns\n", t1);
    printf("矩阵优化耗时：%.0f ns\n", t2);
    printf("矩阵加速比：%.2f x\n\n", t1 / t2);

    printf("数组长度：%d\n", ARR_SIZE);
    printf("求和平凡耗时：%.0f ns\n", t3);
    printf("求和优化耗时：%.0f ns\n", t4);
    printf("求和加速比：%.2f x\n", t3 / t4);

    free(mat); free(vec); free(res); free(arr);
    return 0;
}