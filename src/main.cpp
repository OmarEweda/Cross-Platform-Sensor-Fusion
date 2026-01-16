#include <iostream>
#include <vector>
#include <memory>
#include <csignal>
#include "drivers/sensor_sim.h"
#include "fusion/data_fusion.h"
#include "common.h"

#ifdef PLATFORM_QNX
    #include <sys/netmgr.h>
    #include <sys/neutrino.h>
#endif

// Global flag for graceful shutdown (SIGINT)
std::atomic<bool> keep_running{true};
void signalHandler(int) { keep_running = false; }

int main() {
    // --- PLATFORM SPECIFIC INITIALIZATION ---
    #ifdef PLATFORM_QNX
        std::cout << "[INIT] QNX: Optimizing clock resolution..." << std::endl;
        struct _clockperiod clkper;
        clkper.nsec = 100000; // 100 microseconds
        ClockPeriod(CLOCK_REALTIME, &clkper, nullptr, 0);
    #else
        std::cout << "[INIT] Linux: Using standard CFS scheduler..." << std::endl;
    #endif

    std::signal(SIGINT, signalHandler);
    std::cout << "[INFO] Initializing System Service..." << std::endl;

    // Use Smart Pointers for lifecycle management
    auto temp_sensor = std::make_unique<SensorSim>("TMP_01", 100);
    auto hum_sensor = std::make_unique<SensorSim>("HUM_01", 200);

    temp_sensor->start();
    hum_sensor->start();

    DataFusion fusion_engine;
    fusion_engine.addSensor(temp_sensor.get());
    fusion_engine.addSensor(hum_sensor.get());

    std::cout << "[INFO] System Running. Press Ctrl+C to exit." << std::endl;

    while (keep_running) {
        fusion_engine.process();
        std::cout << "Current Fused Logic Level: " << fusion_engine.getResult() << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    std::cout << "[INFO] Shutting down threads gracefully..." << std::endl;
    temp_sensor->stop();
    hum_sensor->stop();

    return 0;
}