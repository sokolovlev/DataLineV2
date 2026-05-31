//
// Created by Lev on 24.05.2026.
//

#ifndef DATALINE_BOXPULLCLASS_H
#define DATALINE_BOXPULLCLASS_H
#include <vector>
#include <memory>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <thread>
#include "ConfigClass.h"



struct BoxStruct
{
public:
    size_t size;
    std::vector<uint64_t> data;
    int dataLen;

    std::atomic<bool> isFree;
    std::atomic<bool> isLoad;
    std::atomic<size_t>& boxesLoaded;

    explicit BoxStruct(const size_t inBoxSize, std::atomic<size_t>& inBoxesLoaded);

    bool try_tech_lock_for_loading();
    bool try_tech_lock_for_unLoading();

    bool try_lock_for_loading();
    bool try_lock_for_unLoading();

    void releaseAftrLdng() { isLoad.store(true, std::memory_order_release); }
    void releaseAftrUnLdng() { isFree.store(true, std::memory_order_release); }
};

class BoxesPullClass
{
public:

    const ConfigClass& config;
    size_t boxSize;
    std::atomic<size_t> boxesValue;
    size_t BoxDataLen;

    bool isRunning;
    const std::atomic<bool>& endOfFile;
    std::atomic<size_t> boxesLoaded;                //useless but can be used for telelmetry in the future

    std::vector<std::unique_ptr<BoxStruct>> boxes;

    BoxesPullClass(const ConfigClass& inConfig,
                   const std::atomic<bool>& globalEndOfFile);

    void tracking();

    std::vector<std::unique_ptr<BoxStruct>>& getBoxes() {return boxes;}
    const std::atomic<size_t>& getBoxesValue() {return boxesValue;}
};


#endif //DATALINE_BOXPULLCLASS_H