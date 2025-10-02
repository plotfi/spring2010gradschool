
#ifndef _2DCONVOLUTION_KERNEL_H_
#define _2DCONVOLUTION_KERNEL_H_

#include <stdio.h>
#include "2Dconvolution.h"


// Matrix multiplication kernel thread specification
__global__ void ConvolutionKernel(Matrix filterd, Matrix Nd, Matrix Pd)
{

    int tx = threadIdx.x;
    int ty = threadIdx.y;

    int row = blockDim.y * blockIdx.y + ty;
    int col = blockDim.x * blockIdx.x + tx;

    float result = 0;

    unsigned int mbegin = (row < 2)? 2 - row : 0;
    unsigned int mend   = (row > (Nd.height - 3))? Nd.height - row + 2 : 5;
    unsigned int nbegin = (col < 2)? 2 - col : 0;
    unsigned int nend   = (col > (Nd.width - 3))? (Nd.width-col) + 2 : 5;


        for(unsigned int m = mbegin; m < mend; ++m)
        {
            for(unsigned int n = nbegin; n < nend; n++)
            {
                result += filterd.elements[m * 5 + n] * Nd.elements[Nd.width * (row + m - 2) + (col + n - 2)];
            }
        }

if(col < Pd.width && row < Pd.height)
    Pd.elements[row* Pd.width + col] = result;

}

#endif // #ifndef _2DCONVOLUTION_KERNEL_H_
