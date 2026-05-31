//
// Created by Lev on 24.05.2026.
//

#include "BoxesPullClass.h"

BoxStruct::BoxStruct(const size_t inBoxSize, std::atomic<size_t>& inBoxesLoaded)
        : size(inBoxSize)
        , data(size)
        , dataLen(0)
        , boxesLoaded(inBoxesLoaded)

        , isFree(true)
        , isLoad(false)
{}


bool BoxStruct::try_tech_lock_for_loading()
{
        bool expected = true;
        return isFree.compare_exchange_strong(expected, false,
            std::memory_order_acquire, std::memory_order_relaxed);
}

bool BoxStruct::try_tech_lock_for_unLoading()
{
    bool expected = true;
    return isLoad.compare_exchange_strong(expected, false,
        std::memory_order_acquire, std::memory_order_relaxed);
}

bool BoxStruct::try_lock_for_loading()
{
    if (try_tech_lock_for_loading())
    {
        boxesLoaded.fetch_add(1, std::memory_order_relaxed);
        return true;
    }
    return false;
}

bool BoxStruct::try_lock_for_unLoading()
{
    if (try_tech_lock_for_unLoading())
    {
        boxesLoaded.fetch_sub(1, std::memory_order_relaxed);
        return true;
    }
    return false;
}


BoxesPullClass::BoxesPullClass(const std::atomic<bool>& globalEndOfFile,
                            //std::atomic<size_t>& inLoadBoxesCount,
                            const ConfigClass& inConfig)
    : config(inConfig)
    , boxSize(config.getBoxSize())
    , boxesValue(0)
    , BoxDataLen(0)

    , isRunning(true)
    , endOfFile(globalEndOfFile)
    //, loadBoxesCount(inLoadBoxesCount)
{}

void BoxesPullClass::tracking()
{
    while (isRunning)
    {
        int loadCount = 0;
        int freeCount = 0;

        for (int i = 0; i < boxesValue; i++)
        {
            if (boxes[i] -> isLoad == true && boxes[i] -> isFree == false)
                loadCount++;
            else if (!(boxes[i] -> isLoad == true || boxes[i] -> isFree == false))
                freeCount++;
        }

        if (loadCount == boxesValue)
        {
            std::unique_ptr<BoxStruct> box = std::make_unique<BoxStruct>(boxSize,boxesLoaded);
            boxes.push_back(std::move(box));
            boxesValue++;
        }
        else if (freeCount == boxesValue && endOfFile.load() == true)
            isRunning = false;

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}