#pragma once
#include "sensor_base.h"
#include <vector>
#include <memory>
#include <mutex>

class DataFusion {
public:
    void addSensor(SensorBase* sensor);
    void process();
    double getResult() const;

private:
    std::vector<SensorBase*> sensors_;
    double fused_value_{0.0};
    mutable std::mutex mtx_;
};