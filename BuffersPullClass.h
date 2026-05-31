//
// Created by Lev on 22.05.2026.
//

#ifndef DATALINE_BUFFERSCLASS_H
#define DATALINE_BUFFERSCLASS_H

#include <atomic>
#include <vector>
#include <memory>
#include <chrono>
#include <thread>
#include "ConfigClass.h"

struct BufStruct
{
public:
    size_t size;
    std::vector<char> buf;
    size_t dataLen;

    std::atomic<bool> isFree;
    std::atomic<bool> isLoad;

    explicit BufStruct(size_t sizeVal);

    bool try_lock_for_loading();
    bool try_lock_for_unLoading();

    void releaseAftrLdng() { isLoad.store(true,std::memory_order_release); }
    void releaseAftrUnLdng() { isFree.store(true,std::memory_order_release); }
};


class BuffersPullClass
{
public:
    const std::atomic<bool>& endOfFile;
    std::atomic<uint64_t> buffersValue;

    bool isRunning = true;
    size_t bufSz;

    std::vector<std::unique_ptr<BufStruct>> buffers;
    explicit BuffersPullClass(const ConfigClass& config,const std::atomic<bool>& globalEndOfFile);

    void tracking();

    std::vector<std::unique_ptr<BufStruct>>& getBuffers() {return buffers;}
    const std::atomic<size_t>& getBuffersValue() {return buffersValue;}
};


#endif //DATALINE_BUFFERSCLASS_H