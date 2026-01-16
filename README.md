# Embedded Sensor Fusion Framework

A production-grade, multi-threaded sensor data processing service designed for high-reliability embedded environments. This project demonstrates a Hardware Abstraction Layer (HAL) approach to cross-platform development across standard Linux and the QNX Neutrino RTOS.

## Key Features

- **Cross-Platform Architecture**: Unified codebase for Linux and QNX using CMake toolchains and OS-specific hardware optimizations.
- **Thread Safety & Concurrency**: RAII-based thread management using `std::mutex` and `std::atomic` to ensure data integrity across fusion logic.
- **Real-Time Optimization (QNX)**: Implementation of thread priority scheduling (`SCHED_RR`) and clock resolution tuning for deterministic performance.
- **Unit Testing & Mocking**: Comprehensive test suite using GoogleTest and GoogleMock for logic isolation.
- **Modern C++**: Utilization of C++17 standards, smart pointers for zero-leak memory management, and clean interface design.

## Project Structure

```text
├── cmake/                  # Toolchain files for cross-compilation
├── include/
│   ├── sensor_base.h       # HAL Interface
│   ├── common.h            # Platform detection macros
│   └── ipc_protocol.h      # Structured data definitions
├── src/
│   ├── main.cpp            # System orchestrator & signal handling
│   ├── drivers/            # Simulated hardware drivers
│   ├── fusion/             # Thread-safe data processing logic
│   └── ipc/                # Middleware/Communication layer
├── tests/                  # GTest suite and Mock objects
└── CMakeLists.txt
```

## Build Instructions

### Native Linux Build

```bash
mkdir build && cd build
cmake ..
make
./embedded_service
```

### QNX Cross-Compilation

This project includes a custom toolchain file to support QNX SDP 7.x/8.x.

```bash
source /path/to/qnx/qnxsdp-env.sh
mkdir build_qnx && cd build_qnx
cmake -DCMAKE_TOOLCHAIN_FILE=../cmake/qnx.toolchain.cmake ..
make
```

## Technical Highlights

### 1. Deterministic Scheduling

In the QNX build, the service automatically adjusts its thread priorities and names for the System Profiler, allowing for deep performance analysis and ensuring the sensor fusion thread meets its timing constraints.

### 2. Hardware Abstraction (HAL)

By decoupling the fusion logic from the SensorBase interface, the system can be ported from simulated drivers to real I2C/SPI peripherals (e.g., on NVIDIA Jetson or STM32) without modifying the core application logic.

### 3. IPC Readiness

The internal data structures are aligned for low-latency serialization, making the framework ready for integration with SOME/IP, gRPC, or ZeroMQ.

## Testing

The project uses GoogleMock to simulate sensor hardware failures and edge cases (e.g., zero-sensor input, out-of-range values).

```bash
# To run unit tests
cd build
./unit_tests
```

## Why this project exists

I built this to demonstrate a clean-code approach to embedded systems where portability and reliability are paramount. It showcases the ability to handle the nuances of a microkernel RTOS (QNX) alongside the flexibility of Embedded Linux.
