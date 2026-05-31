//
// Created by Lev on 22.05.2026.
//

#include "BuffersPullClass.h"

BufStruct::BufStruct(size_t sizeVal)
        : size(sizeVal)
        , buf(size)
        , dataLen(0)

        , isFree(true)
        , isLoad(false)
{}

bool BufStruct::try_lock_for_loading()
{
        bool expected = true;
        return isFree.compare_exchange_strong(expected,false);
}

bool BufStruct::try_lock_for_unLoading()
{
        bool expected = true;
        return isLoad.compare_exchange_strong(expected,false);
}

BuffersPullClass::BuffersPullClass(const ConfigClass& config,const std::atomic<bool>& globalEndOfFile)

        : bufSz(config.getBufSize())
        , buffers(0)
        , buffersValue(0)
        , endOfFile(globalEndOfFile)

{
        buffers.reserve(384);
}

void BuffersPullClass::tracking()
{
        while (isRunning)
        {
                int loadCount = 0;
                int freeCount = 0;

                for (int i = 0; i < buffersValue; i++)
                {
                        if (buffers[i] -> isLoad == true && buffers[i] -> isFree == false)
                                loadCount++;
                        else if (!(buffers[i] -> isLoad == true || buffers[i] -> isFree == false))
                                freeCount++;
                }

                if (loadCount == buffersValue)
                {
                        std::unique_ptr<BufStruct> buf = std::make_unique<BufStruct>(bufSz);
                        buffers.push_back(std::move(buf));
                        buffersValue++;
                }
                else if (freeCount == buffersValue && endOfFile.load() == true)
                        isRunning = false;

                std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
}