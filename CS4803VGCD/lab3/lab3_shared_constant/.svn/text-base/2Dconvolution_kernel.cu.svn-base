
#ifndef _2DCONVOLUTION_KERNEL_H_
#define _2DCONVOLUTION_KERNEL_H_

#include <stdio.h>
#include "2Dconvolution.h"


__constant__ float Ms[KERNEL_SIZE * KERNEL_SIZE];


extern "C" void setConvolutionKernel(Matrix filterd)
{
    int size = filterd.width * filterd.height * sizeof(float);
    cudaMemcpyToSymbol(Ms, filterd.elements, size);
}

// Matrix multiplication kernel thread specification
__global__ void ConvolutionKernel(Matrix filterd, Matrix Nd, Matrix Pd)
{
    //__shared__ float Ms[KERNEL_SIZE][KERNEL_SIZE];
    __shared__ float Ns[20][20];

    int tx = threadIdx.x;
    int ty = threadIdx.y;


    int by = blockIdx.y;
    int bx = blockIdx.x;




    float result = 0;
/*
    for(unsigned int m = 0; m < filterd.height; ++m)
    {
        for(unsigned int n = 0; n < filterd.width; n++)
        {
            Ms[m][n] = filterd.elements[m * filterd.width + n];
        }
    }
*/
//    __syncthreads();

 /*   Ns[ty][tx] =
        (row  < Nd.height +2  &&
        col  < Nd.width +2  &&
        2 <= row &&
        2 <= col) ?
        Nd.elements[Nd.width*(row - 2) + (col - 2)]:
        0;
*/

//    if ((row  < (Nd.height +2))  &&
//        (col  < (Nd.width +2))  &&
//        (2 <= row) &&
 //       (2 <= col))
//
     if(   (by == 0 && (ty == 1 || ty == 0)) ||
        (by == gridDim.y -1 && (ty == 19 || ty == 18)) ||
        (bx == 0 && (tx == 1 || tx == 0)) ||
        (bx == gridDim.x -1 && (tx == 19 || tx == 18)))
    {
        Ns[ty][tx] = 0;
    }
    else
    {
        Ns[ty][tx] = Nd.elements[(BLOCK_SIZE * Nd.width * by) + (bx * BLOCK_SIZE) + (ty - 2)* Nd.width + tx -2 ];

//        printf("Outside: %d %d\n", ty tx);

    }




    __syncthreads();



/*
   // printf(".\n");
   if (row == 0 && col==20)
    {
        for(int i = 0; i < 20; i++)
        {
            for(int j = 0; j < 20; j++)
            {
                printf("%f ", Ns[i][j]);
            }
            printf("\n");
        }
    }
  */

   // printf("-\n");

    if (2 <= ty && 2 <= tx && ty <= 17 && tx <= 17)
    {

        for(unsigned int m = 0; m < 5; ++m)
        {
            for(unsigned int n = 0; n < 5; n++)
            {
                // result += Ms[m][n] * Ns[ty + m - KERNEL_SIZE/2 ][tx + n - KERNEL_SIZE/2 ];
                // result += filterd.elements[m * 5 + n] * Nd.elements[Nd.width * (row + m - 2) + (col + n - 2)];
                // result += Ms[m][n] * Nd.elements[Nd.width*(row + m - 2) + (col+n - 2)];

                result += Ms[m * 5 +n] * Ns[ty + m -2 ] [tx + n -2 ];
            }
        }

      //  if (col >= Pd.width || row >= Pd.height || row < 0 || col < 0)
      //      printf("out of bound:%d %d\n", row, col);


   // if(col < Pd.width + 2 && row < Pd.height + 2)
//        Pd.elements[(row-2) * Pd.width + col-2] = result;
       Pd.elements[(BLOCK_SIZE * Pd.width * by) + (bx * BLOCK_SIZE) + (ty - 2)* Pd.width + tx -2 ]  = result;
    }

  //  __syncthreads();

    //if(col < Pd.width && row < Pd.height)
    //if (2 <= ty && 2 <= tx && ty <= 17 && tx <= 17)
}

#endif // #ifndef _2DCONVOLUTION_KERNEL_H_
