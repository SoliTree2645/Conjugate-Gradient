cmake_minimum_required(VERSION 3.16)

project(ConjugateGradient LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cg
    main.cpp
    cg.cpp
    dense/dense_matrix.cpp
    dense/dense_matvec.cpp
    sparse/csr_matrix.cpp
    sparse/csr_spmv.cpp 
    read_mtx.cpp
)

target_include_directories(cg PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(cg PRIVATE
    PROJECT_ROOT_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

target_compile_options(cg PRIVATE
    -Wall
    -Wextra
    -pedantic
)