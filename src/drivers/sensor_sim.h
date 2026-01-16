#pragma once
#include "sensor_base.h"
#include <thread>
#include <atomic>
#include <random>
#include <mutex>

class SensorSim : public SensorBase {
public:
    SensorSim(const std::string& name, int freq_ms);
    ~SensorSim() override;

    void start() override;
    void stop() override;
    double readValue() const override;

private:
    void run();
    
    int frequency_ms_;
    std::atomic<bool> running_{false};
    mutable std::mutex data_mtx_;
    double current_value_{0.0};
    
    std::thread worker_thread_;
    std::default_random_engine generator_;
    std::uniform_real_distribution<double> distribution_;
};