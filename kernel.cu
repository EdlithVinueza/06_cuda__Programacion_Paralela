#include <iostream>

__global__
void suma_kernel(float*a, float*b, float*c, int size) {
    int index = blockIdx.x * blockDim.x + threadIdx.x;
    if (index < size) {
        c[index] = a[index] + b[index];
    }
}

extern "C"
void suma_paralela(float*a, float*b, float*c, int size) {
   int thread_per_block = 1024;
   int numb_block = std::ceil((float)size / thread_per_block);
   std::printf("num_blocks: %d, num_threads: %d \n", numb_block, thread_per_block);
   suma_kernel<<<numb_block, thread_per_block>>>(a, b, c, size);
}