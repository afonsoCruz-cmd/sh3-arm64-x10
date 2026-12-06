# Cross-compilação para o Game Stick X10 (Linux ARM64).
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_C_COMPILER aarch64-linux-gnu-gcc-13)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++-13)
set(CMAKE_ASM_COMPILER aarch64-linux-gnu-gcc-13)

get_filename_component(SH3_PROJECT_ROOT "${CMAKE_CURRENT_LIST_DIR}" ABSOLUTE)
set(X10_SYSROOT "${SH3_PROJECT_ROOT}/sysroot-x10" CACHE PATH "Sysroot do Game Stick X10")
set(CMAKE_SYSROOT "${X10_SYSROOT}")
set(CMAKE_FIND_ROOT_PATH "${X10_SYSROOT}")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# O cross-GCC do Ubuntu mantém os headers e bibliotecas do host como padrão mesmo
# com --sysroot. Coloque os arquivos do X10 primeiro para não herdar uma glibc
# mais nova que a do aparelho.
add_compile_options("-isystem${X10_SYSROOT}/usr/include")
add_link_options(
    "-B${X10_SYSROOT}/usr/lib64"
    "-L${X10_SYSROOT}/lib64"
    "-L${X10_SYSROOT}/usr/lib64"
)

list(APPEND CMAKE_MODULE_PATH "${SH3_PROJECT_ROOT}/cmake")
