#include <fmt/core.h>

#include <cuda_runtime.h>

const size_t VECTOR_SIZE = 1024;
extern "C" void suma_paralela(float*a, float*b, float*c, int size);

int main()
{

    float *h_A = new float[VECTOR_SIZE];
    float *h_B = new float[VECTOR_SIZE];
    float *h_C = new float[VECTOR_SIZE];

    for(int i=0; i<VECTOR_SIZE; i++) {
        h_A[i] = 1.0f;
        h_B[i] = 2.0f;
        h_C[i] = 0.0f;
    }
    
    //--divice
    float *d_A;
    float *d_B;
    float *d_C;

    size_t size_int_bytes = VECTOR_SIZE * sizeof(float);

    cudaMalloc(&d_A, size_int_bytes);
    cudaMalloc(&d_B, size_int_bytes);
    cudaMalloc(&d_C, size_int_bytes);

    //COPIAR: HOST-TO-DEVICE
    cudaMemcpy(d_A, h_A, size_int_bytes, cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, h_B, size_int_bytes, cudaMemcpyHostToDevice);

    //--invocr kernel
    suma_paralela(d_A, d_B, d_C, VECTOR_SIZE);

    //copiar: device to host
    cudaMemcpy(h_C, d_C, size_int_bytes, cudaMemcpyDeviceToHost);

    //imprimir el resultado
     for(int i=0; i<10; i++) {
        fmt::print("h_C[{}] = {}\n", i, h_C[i]);
    }
    //liberar memoria
    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);
    
    delete[] h_A;
    delete[] h_B;
    delete[] h_C;
  
    return 0;
}
