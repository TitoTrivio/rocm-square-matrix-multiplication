#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <hip/hip_runtime.h>

void fill_square_matrix(int * const matrix, size_t const size);
void print_square_matrix(int const * const matrix, size_t const size);
__global__ void square_matrix_multiplication(int const * const A, int const * const B, int * const C, size_t const size);

int main()
{
    srand(time(0));

    const size_t size = 8;

    int *A, *B, *C;

    hipMallocManaged(&A, sizeof(*A) * size * size);
    hipMallocManaged(&B, sizeof(*B) * size * size);
    hipMallocManaged(&C, sizeof(*C) * size * size);

    fill_square_matrix(A, size);
    fill_square_matrix(B, size);

    printf("A\n");
    print_square_matrix(A, size);
    printf("\nB\n");
    print_square_matrix(B, size);

    dim3 gridDim(1);
    dim3 blockDim(size, size);

    square_matrix_multiplication<<<gridDim, blockDim>>>(A, B, C, size);

    hipDeviceSynchronize();

    printf("\nA * B\n");
    print_square_matrix(C, size);

    hipFree(A);
    hipFree(B);
    hipFree(C);

    return 0;
}

void fill_square_matrix(int * const matrix, size_t const size)
{
  for (size_t i = 0; i < size; ++i)
  {
    for (size_t j = 0; j < size; ++j)
        matrix[i * size + j] = rand() % 10;
  }
}

void print_square_matrix(int const * const matrix, size_t const size)
{
    for (size_t i = 0; i < size; ++i)
    {
        for (size_t j = 0; j < size; ++j)
            printf("[%3d]", matrix[i * size + j]);

        printf("\n");
    }
}

__global__ void square_matrix_multiplication(int const * const A, int const * const B, int * const C, size_t const size)
{
    unsigned int i = blockIdx.y * blockDim.y + threadIdx.y;
    unsigned int j = blockIdx.x * blockDim.x + threadIdx.x;

    if (i >= size || j >= size)
        return;

    int sum = 0;

    for (size_t k = 0; k < size; ++k)
        sum += A[i * size + k] * B[k * size + j];

    C[i * size + j] = sum;
}

