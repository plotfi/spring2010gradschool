// Matrix Multiplication Improvements
// Puyan Lotfi
// Post Lab2, for CS4803DGC

#ifndef _MATRIXMUL_KERNEL_H_
#define _MATRIXMUL_KERNEL_H_

#include "matrixmul.h"

__global__ void MatrixMulKernel(Matrix M, Matrix N, Matrix P)
{
    __shared__ typeof(*M.elements) Ms[BLOCK_SIZE][BLOCK_SIZE + 1];
    __shared__ typeof(*N.elements) Ns[BLOCK_SIZE][BLOCK_SIZE + 1];

    int tx = threadIdx.x;
    int ty = threadIdx.y;

    int row = blockDim.y * blockIdx.y + ty;
    int col = blockDim.x * blockIdx.x + tx;

    typeof(*P.elements) result = 0;

    for (int block = 0;
         block < M.width;
         block += BLOCK_SIZE)
    {
        int xoffset = block + tx;
        int yoffset = block + ty;

        Ms[ty][tx] =
            xoffset < M.width && row < M.height ?
            M.elements[row * M.width + xoffset] :
            0;

        Ns[ty][tx] =
            yoffset < N.height && col < N.width ?
            N.elements[yoffset * N.width + col] :
            0;

        __syncthreads();

        for (int k = 0; k < BLOCK_SIZE; k++)
        {
            result += Ms[ty][k] * Ns[k][tx];
        }
        __syncthreads();
    }

    if(col < P.width && row < P.height)
        P.elements[row * P.width + col] = result;
}

#endif // #ifndef _MATRIXMUL_KERNEL_H_

