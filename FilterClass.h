//
// Created by Lev on 23.05.2026.
//

#ifndef DATALINE_FILTERCLASS_H
#define DATALINE_FILTERCLASS_H

#include <memory>
#include "BuffersPullClass.h"
//#include "container.h"
#include "BoxesPullClass.h"

class FilterClass
{
    const ConfigClass& config;
    bool isRunning = true;

    std::atomic<int>& filtersLoaded;

    std::vector<std::unique_ptr<BufStruct>>& buffers;
    const std::atomic<int>& buffersValue;
    const uint64_t bufSize;

    std::vector<std::unique_ptr<BoxStruct>>& boxes;
    const std::atomic<int>& boxesValue;
    const uint64_t boxSize;

    std::vector<char> temp;
public:
    FilterClass(const ConfigClass& inConfig,
                std::vector<std::unique_ptr<BufStruct>>& inBuffers,
                std::vector<std::unique_ptr<BoxStruct>>& inBoxes,
                std::atomic<int>& inBuffersValue,
                std::atomic<int>& inBoxesValue,
                std::atomic<int>& inFiltersLoaded);


    void processing();
};


#endif //DATALINE_FILTERCLASS_H