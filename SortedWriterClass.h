//
// Created by Lev on 24.05.2026.
//

#ifndef DATALINE_SORTEDWRITERCLASS_H
#define DATALINE_SORTEDWRITERCLASS_H

#include <vector>
#include <atomic>
#include <thread>
#include <filesystem>
#include "techOps.h"
#include <fstream>
#include "BuffersPullClass.h"
#include "BoxesPullClass.h"
#include <algorithm>

class SortedWriterClass
{
    uint64_t bufSize;

    std::atomic<uint64_t> outFileNum;
    const ConfigClass& config;

    const BoxesPullClass& boxPull;
    std::vector<std::unique_ptr<BoxStruct>>& boxes;

    bool isRunning;
public:
    SortedWriterClass(std::vector<std::unique_ptr<BoxStruct>>& inBoxes, const BoxesPullClass& boxPull, const ConfigClass& inConfig);
    void write();
};


#endif //DATALINE_SORTEDWRITERCLASS_H