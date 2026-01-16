#pragma once
#include <cstdint>

/**
 * @brief Structured data format mimicking SOME/IP or Protobuf.
 */
struct SensorDataPacket {
    uint32_t sensor_id;
    double value;
    uint64_t timestamp;
    uint8_t status; // 0=OK, 1=Error, 2=Stale
};