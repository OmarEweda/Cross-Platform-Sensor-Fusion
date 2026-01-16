# qnx.toolchain.cmake
set(CMAKE_SYSTEM_NAME QNX)

set(QNX_HOST $ENV{QNX_HOST})
set(QNX_TARGET $ENV{QNX_TARGET})

# FIX: Changed 'aarch64' to 'aarch64le' to match your compiler's available targets
set(QNX_ARCH aarch64le) 

set(CMAKE_C_COMPILER ${QNX_HOST}/usr/bin/qcc)
set(CMAKE_CXX_COMPILER ${QNX_HOST}/usr/bin/q++)

# Use CACHE STRING to prevent the flags from doubling up on every cmake run
set(CMAKE_C_FLAGS "-Vgcc_nto${QNX_ARCH}" CACHE STRING "QNX C Flags")
set(CMAKE_CXX_FLAGS "-Vgcc_nto${QNX_ARCH}" CACHE STRING "QNX CXX Flags")

set(CMAKE_SYSROOT ${QNX_TARGET})