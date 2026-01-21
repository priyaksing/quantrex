#pragma once
#include <chrono>
#include <iostream>
#include <unordered_map>
using namespace std;

class Metrics {
    private:
        unordered_map<int, chrono::high_resolution_clock::time_point> timers;
        string _latency;

    public:
        void begin(int id, string latency);
        void stop(int id);
};