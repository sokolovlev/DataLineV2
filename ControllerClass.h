//
// Created by Lev on 24.05.2026.
//

#ifndef DATALINE_CONTROLLERCLASS_H
#define DATALINE_CONTROLLERCLASS_H

#include <thread>
#include <vector>
#include "FilterClass.h"
#include "BoxesPullClass.h"

class ControllerClass
{
    std::atomic<int> filtersLoaded;
    std::atomic<bool> globalEndOfFile;
    const ConfigClass& config;

    std::vector<std::unique_ptr<BufStruct>>& buffers;
    std::atomic<int>& buffersValue;

    std::vector<std::unique_ptr<BoxStruct>>& boxes;
    std::atomic<int>& boxesValue;

    std::vector<std::unique_ptr<std::thread>> filters;
    std::vector<std::unique_ptr<std::thread>> writers;

    ControllerClass(const ConfigClass& inConfig);

    void run();
};


#endif //DATALINE_CONTROLLERCLASS_H