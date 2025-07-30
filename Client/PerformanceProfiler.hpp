#pragma once
#include <chrono>
#include <string>
#include <iostream>
#include <unordered_map>

class PerformanceProfiler {
public:
    static PerformanceProfiler& getInstance() {
        static PerformanceProfiler instance;
        return instance;
    }
    
    void startTimer(const std::string& name) {
        timers[name] = std::chrono::high_resolution_clock::now();
    }
    
    void endTimer(const std::string& name) {
        auto endTime = std::chrono::high_resolution_clock::now();
        auto it = timers.find(name);
        if (it != timers.end()) {
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - it->second);
            results[name] = duration.count();
            timers.erase(it);
        }
    }
    
    void printResults() {
        std::cout << "\n=== PERFORMANCE PROFILER ===\n";
        for (const auto& [name, duration] : results) {
            std::cout << name << ": " << duration << " microseconds\n";
        }
        std::cout << "============================\n";
    }
    
    void reset() {
        results.clear();
        timers.clear();
    }

private:
    std::unordered_map<std::string, std::chrono::high_resolution_clock::time_point> timers;
    std::unordered_map<std::string, long long> results;
};

// Macro pour faciliter l'utilisation
#define PROFILE_START(name) PerformanceProfiler::getInstance().startTimer(name)
#define PROFILE_END(name) PerformanceProfiler::getInstance().endTimer(name)
#define PROFILE_PRINT() PerformanceProfiler::getInstance().printResults()
#define PROFILE_RESET() PerformanceProfiler::getInstance().reset()
