cmake_minimum_required(VERSION 3.16)

project(Cuda01)

enable_language(CXX CUDA)

find_package(fmt CONFIG REQUIRED)
#find_package(Stb REQUIRED)
#find_package(Freetype REQUIRED)
#find_package(SFML COMPONENTS Network Graphics Window Audio System CONFIG REQUIRED)

#--
add_executable(cuda01
    main.cpp
    kernel.cu
    )

target_link_libraries(cuda01  PRIVATE 
    fmt::fmt
    cudart
)

