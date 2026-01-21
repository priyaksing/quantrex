#include "Metrics.h"

void Metrics::begin(int id, string latency) {
    timers[id] = chrono::high_resolution_clock::now();
    _latency = latency;
}

void Metrics::stop(int id) {
    auto end = chrono::high_resolution_clock::now();
    auto start = timers[id];    
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start).count();

    cout << endl << "[Latency] " << _latency << " completed in " << duration << " ms" << endl << endl;
}