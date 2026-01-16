#include "sensor_sim.h"
#include <chrono>
#include <pthread.h> // Required for platform-specific thread settings
#include <sched.h>   // Required for SCHED_RR
#include "common.h"

#ifdef PLATFORM_QNX
    #include <sys/neutrino.h>
    #include <sys/netmgr.h>
#endif

SensorSim::SensorSim(const std::string& name, int freq_ms)
    : SensorBase(name), frequency_ms_(freq_ms), distribution_(20.0, 30.0) {}

SensorSim::~SensorSim() {
    stop();
}

void SensorSim::start() {
    if (running_) return;
    running_ = true;
    
    worker_thread_ = std::thread([this]() {
        // --- PLATFORM SPECIFIC SETUP ---
        #ifdef PLATFORM_QNX
            // QNX: Set thread name for the System Profiler
            pthread_setname_np(pthread_self(), name_.c_str());
            
            // QNX: Set Real-Time priority (e.g., 10)
            struct sched_param params;
            params.sched_priority = 10;
            pthread_setschedparam(pthread_self(), SCHED_RR, &params);
        #elif defined(PLATFORM_LINUX)
            // Linux: Set thread name for prctl/htop
            pthread_setname_np(pthread_self(), name_.substr(0, 15).c_str());
        #endif

        this->run();
    });
}

void SensorSim::stop() {
    running_ = false;
    if (worker_thread_.joinable()) {
        worker_thread_.join();
    }
}

void SensorSim::run() {
    while (running_) {
        {
            std::lock_guard<std::mutex> lock(data_mtx_);
            current_value_ = distribution_(generator_);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(frequency_ms_));
    }
}

double SensorSim::readValue() const {
    std::lock_guard<std::mutex> lock(data_mtx_);
    return current_value_;
}