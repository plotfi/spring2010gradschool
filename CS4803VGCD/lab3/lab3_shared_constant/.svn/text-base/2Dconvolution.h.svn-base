
#ifndef _MATRIXMUL_H_
#define _MATRIXMUL_H_

// Thread block size
#define KERNEL_SIZE 5
#define BLOCK_SIZE 16
#define MATRIX_SIZE 4096

// Matrix Structure declaration
typedef struct {
    unsigned int width;
    unsigned int height;
    unsigned int pitch;
    float* elements;
} Matrix;

__global__ void ConvolutionKernel(Matrix M, Matrix N, Matrix P);


#endif // _MATRIXMUL_H_

