#pragma once
#include <string>
#include "common.h"

/**
 * @brief Hardware Abstraction Layer (HAL) for sensors.
 * Demonstrates interface design for cross-platform portability.
 */
class SensorBase {
public:
    explicit SensorBase(std::string name) : name_(std::move(name)) {}
    virtual ~SensorBase() = default;

    virtual void start() = 0;
    virtual void stop() = 0;
    virtual double readValue() const = 0;

    std::string getName() const { return name_; }

protected:
    std::string name_;
};