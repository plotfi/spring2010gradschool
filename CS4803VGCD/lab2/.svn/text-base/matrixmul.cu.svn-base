


#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include <time.h>

// includes, project
#include <cutil.h>

// includes, kernels
#include <matrixmul_kernel.cu>

////////////////////////////////////////////////////////////////////////////////
// declarations, forward

extern "C"
void computeGold(float*, const float*, const float*, unsigned int, unsigned int, unsigned int);

Matrix AllocateDeviceMatrix(const Matrix M);
Matrix AllocateMatrix(int height, int width, int init);
void CopyToDeviceMatrix(Matrix Mdevice, const Matrix Mhost);
void CopyFromDeviceMatrix(Matrix Mhost, const Matrix Mdevice);
int ReadFile(Matrix* M, char* file_name);
void WriteFile(Matrix M, char* file_name);
void FreeDeviceMatrix(Matrix* M);
void FreeMatrix(Matrix* M);

void MatrixMulOnDevice(const Matrix M, const Matrix N, Matrix P);

void printMatrix(Matrix matrix, char* name, int rows)
{
    if (!name) name = "";
    if (rows < 1) rows = 1;

    printf("\nMatrix %s:\n", name);

    for (int i = 0, rowcount = 0; i < matrix.width * matrix.height && rowcount < rows; i++)
    {
        printf("%f ", matrix.elements[i]);
        if (!((i+1) % matrix.width))
        {
            ++rowcount;
            printf("\n");
        }
    }

}

#define TEST_LAB2 0

////////////////////////////////////////////////////////////////////////////////
// Program main
////////////////////////////////////////////////////////////////////////////////
int main(int argc, char** argv) {


    //  gpu id code, for debug (My macbook has 2 video cards, one is fast, the other is low power):
    /*
       cudaDeviceProp deviceProp; 
       int deviceCount,dev;

       dev = cutGetMaxGflopsDeviceId();
       cudaSetDevice(dev);
       if(cudaGetDeviceCount(&deviceCount) || deviceCount <= 0){
       fprintf(stderr,"No CUDA devices\n");
       exit(EXIT_FAILURE);
       }
       for(unsigned k = 0 ; k < deviceCount ; ++k){
       cudaGetDeviceProperties(&deviceProp,k); 
       if(deviceProp.warpSize <= 1){ 
       fprintf(stderr,"Warning: CUDA Emulation detected!\n"); 
       }else{
       printf("Device %d: %d warps!\n",k,deviceProp.warpSize);
       }
       }
     */

    Matrix  M;
    Matrix  N;
    Matrix  P;
    int errorM = 0, errorN = 0;


    srand(time(NULL));

#if TEST_LAB2
    int a, b, c;
    a = b = c =  1500;
#else
    int a = rand() % 1024;
    //a -= a%BLOCK_SIZE;
    int b = rand() % 1024;
    //b -= b%BLOCK_SIZE;
    int c = rand() % 1024;
    //c -= c%BLOCK_SIZE;
#endif


    printf("Matrix Dim A: %d\n", a);
    printf("Matrix Dim B: %d\n", b);
    printf("Matrix Dim C: %d\n", c) ;
    printf("BLOCK SIZE: %d\n", BLOCK_SIZE);


    if(argc != 5 && argc != 4) 
    {
        // Allocate and initialize the matrices
        M  = AllocateMatrix(a, b, 1);
        N  = AllocateMatrix(M.width, c, 1);
        P  = AllocateMatrix(M.height, N.width, 0);
    }
    else
    {
        // Allocate and read in matrices from disk
        int* params = NULL; //(int*)malloc(3 * sizeof(int));
        unsigned int data_read = 3;
        cutReadFilei(argv[1], &params, &data_read, true);
        if(data_read != 3){
            printf("Error reading parameter file\n");
            return 1;
        }

        M  = AllocateMatrix(params[0], params[1], 0);
        N  = AllocateMatrix(params[1], params[2], 0);        
        P  = AllocateMatrix(params[0], params[2], 0);
        errorM = ReadFile(&M, argv[2]);
        errorN = ReadFile(&N, argv[3]);
        if(errorM  || errorN )
        {
            printf("Error reading input files %d, %d\n", errorM, errorN);
            return 1;
        }
    }


    // compute the matrix multiplication on the CPU for comparison
    Matrix reference = AllocateMatrix(P.height, P.width, 0);

    unsigned int timer = 0;
    CUT_SAFE_CALL( cutCreateTimer( &timer));    
    CUT_SAFE_CALL( cutStartTimer( timer));

    computeGold(reference.elements, M.elements, N.elements, M.height, M.width, N.width);

    CUT_SAFE_CALL( cutStopTimer( timer));    
    float seq_time =  cutGetTimerValue( timer);

    printf( "SEQ-Processing time: %f (ms)\n", seq_time);

    timer = 0;
    CUT_SAFE_CALL( cutCreateTimer( &timer));    
    CUT_SAFE_CALL( cutStartTimer( timer));

    // M * N on the device
    MatrixMulOnDevice(M, N, P);

    CUT_SAFE_CALL( cutStopTimer( timer));
    float par_time = cutGetTimerValue( timer);
    printf( "PAR-Processing time: %f (ms)\n", par_time);
    printf("Speedup: %f\n", (par_time >0)  ? seq_time/par_time : 0); 

    CUT_SAFE_CALL( cutDeleteTimer( timer));


    // in this case check if the result is equivalent to the expected soluion
    CUTBoolean res = cutComparefe(reference.elements, P.elements, P.height*P.width, 0.001f);

    printf("Test %s\n", (1 == res) ? "PASSED" : "FAILED");

    if(argc == 5)
    {
        WriteFile(P, argv[4]);
    }
    else if(argc == 2)
    {
        WriteFile(P, argv[1]);
    }


#if TEST_LAB2
#else
    printMatrix(reference, "R", 1);
    printMatrix(P, "P", 1);
#endif
    //    printMatrix(M, "M", 2);
    //    printMatrix(N, "N", 2);

    // Free matrices
    FreeMatrix(&M);
    FreeMatrix(&N);
    FreeMatrix(&P);
    return 0;
}


////////////////////////////////////////////////////////////////////////////////
//! Run a simple test for CUDA
////////////////////////////////////////////////////////////////////////////////
void MatrixMulOnDevice(const Matrix M, const Matrix N, Matrix P)
{
    Matrix Md = AllocateDeviceMatrix(M);
    Matrix Nd = AllocateDeviceMatrix(N);
    Matrix Pd = AllocateDeviceMatrix(P);

    CopyToDeviceMatrix(Md, M);
    CopyToDeviceMatrix(Nd, N);
    CopyToDeviceMatrix(Pd, P);

    int mod_width = P.width % BLOCK_SIZE;
    int mod_height = P.height % BLOCK_SIZE;

    int padded_width  = mod_width  ? P.width  - mod_width  + BLOCK_SIZE : P.width;
    int padded_height = mod_height ? P.height - mod_height + BLOCK_SIZE : P.height;

    dim3 threads(BLOCK_SIZE, BLOCK_SIZE);
    dim3 blocks(padded_width/threads.x, padded_height/threads.y);

    MatrixMulKernel<<<blocks, threads >>>(Md, Nd, Pd);

    CopyFromDeviceMatrix(P, Pd);

    FreeDeviceMatrix(&Md);
    FreeDeviceMatrix(&Nd);
    FreeDeviceMatrix(&Pd);
}

// Allocate a device matrix of same size as M.
Matrix AllocateDeviceMatrix(const Matrix M)
{
    Matrix Mdevice = M;
    int size = M.width * M.height * sizeof(float);
    cudaMalloc((void**)&Mdevice.elements, size);
    return Mdevice;
}

// Allocate a device matrix of dimensions height*width
//    If init == 0, initialize to all zeroes.  
//    If init == 1, perform random initialization.
//  If init == 2, initialize matrix parameters, but do not allocate memory 
Matrix AllocateMatrix(int height, int width, int init)
{
    Matrix M;
    M.width = M.pitch = width;
    M.height = height;
    int size = M.width * M.height;
    M.elements = NULL;

    // don't allocate memory on option 2
    if(init == 2)
        return M;

    M.elements = (float*) malloc(size*sizeof(float));

    for(unsigned int i = 0; i < M.height * M.width; i++)
    {
        M.elements[i] = (init == 0) ? (0.0f) : (rand()*3 / (float)RAND_MAX);
    }
    return M;
}    

// Copy a host matrix to a device matrix.
void CopyToDeviceMatrix(Matrix Mdevice, const Matrix Mhost)
{
    int size = Mhost.width * Mhost.height * sizeof(float);
    Mdevice.height = Mhost.height;
    Mdevice.width = Mhost.width;
    Mdevice.pitch = Mhost.pitch;
    cudaMemcpy(Mdevice.elements, Mhost.elements, size, 
            cudaMemcpyHostToDevice);
}

// Copy a device matrix to a host matrix.
void CopyFromDeviceMatrix(Matrix Mhost, const Matrix Mdevice)
{
    int size = Mdevice.width * Mdevice.height * sizeof(float);
    cudaMemcpy(Mhost.elements, Mdevice.elements, size, 
            cudaMemcpyDeviceToHost);
}

// Free a device matrix.
void FreeDeviceMatrix(Matrix* M)
{
    cudaFree(M->elements);
    M->elements = NULL;
}

// Free a host Matrix
void FreeMatrix(Matrix* M)
{
    free(M->elements);
    M->elements = NULL;
}

// Read a floating point matrix in from file
// Returns zero if the number of elements read is 
//  equals M.height * M.width, and 1 otherwise
int ReadFile(Matrix* M, char* file_name)
{
    unsigned int data_read = M->height*M->width;
    cutReadFilef(file_name, &(M->elements), &data_read, true);
    return (data_read != (M->height * M->width));
}

// Write a 16x16 floating point matrix to file
void WriteFile(Matrix M, char* file_name)
{
    cutWriteFilef(file_name, M.elements, M.width*M.height,
            0.0001f);
}
