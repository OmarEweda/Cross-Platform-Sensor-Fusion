#include "data_fusion.h"
#include <numeric>
#include <vector>
#include <mutex>

void DataFusion::addSensor(SensorBase* sensor) {
    sensors_.push_back(sensor);
}

void DataFusion::process() {
    if (sensors_.empty()) return;

    double sum = 0.0;
    for (const auto& s : sensors_) {
        sum += s->readValue();
    }

    std::lock_guard<std::mutex> lock(mtx_);
    fused_value_ = sum / sensors_.size();
}

double DataFusion::getResult() const {
    std::lock_guard<std::mutex> lock(mtx_);
    return fused_value_;
}