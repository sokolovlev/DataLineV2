//
// Created by Lev on 24.05.2026.
//

#ifndef DATALINE_TELEMETRYCLASS_H
#define DATALINE_TELEMETRYCLASS_H

#include <atomic>
#include <thread>

class TelemetryClass
{
public:
    std::atomic<size_t> loadBoxesCount;
    TelemetryClass()
        : loadBoxesCount(0)
    {}

};


#endif //DATALINE_TELEMETRYCLASS_H