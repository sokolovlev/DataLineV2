//
// Created by Lev on 23.05.2026.
//

#include "FilterClass.h"

FilterClass::FilterClass(const ConfigClass& inConfig,
                        std::vector<std::unique_ptr<BufStruct>>& inBuffers,
                        std::vector<std::unique_ptr<BoxStruct>>& inBoxes,
                        std::atomic<int>& inBuffersValue,
                        std::atomic<int>& inFiltersLoaded,
                        std::atomic<int>& inBoxesValue)

    : config(inConfig)

    , buffers(inBuffers)
    , buffersValue(inBuffersValue)
    , bufSize(config.getBufSize())

    , filtersLoaded(inFiltersLoaded)

    , boxes(inBoxes)
    , boxesValue(inBoxesValue)
    , boxSize(config.getBoxSize())

    , temp(bufSize)
{}

void FilterClass::processing()
{
    std::atomic<size_t> STUB_CNT = 0;  // stub for cases where atomic boxesLoaded counter not needed
    int i = 0;
    int cnt = 0;
    BoxStruct localBox(boxSize, STUB_CNT);

    while (isRunning)
    {
        if (i < buffersValue)
            i++;
        else
            i = 0;

        bool isNum;
        std::string number;

        if (buffers[i] -> try_lock_for_unLoading())
        {
            uint64_t bufDataLen = buffers[i] -> dataLen;
            std::swap(buffers[i] -> buf, temp);
            buffers[i] -> dataLen = 0;
            buffers[i] -> releaseAftrUnLdng();

            filtersLoaded++;

            for (int k = 0; k < bufDataLen; k++)
            {
                char sym = temp[k];
                if (cnt < boxSize)
                {
                    if ((sym == ',') || sym == ';' || sym == '\n')
                    {
                        isNum = false;
                        localBox.data[cnt] = std::stoull(number);
                        cnt++;
                        number.clear();
                    }
                    else
                    {
                        if (isNum == true)
                            number += sym;
                        else
                            isNum = true;
                        cnt++;
                    }
                }
                else
                {
                    int iter = 0;
                    localBox.dataLen = cnt;

                    while (isRunning)
                    {
                        if (i < boxesValue)
                            iter++;
                        else
                            iter = 0;

                        if (boxes[iter] -> try_lock_for_loading())
                        {
                            boxes[iter] -> dataLen = localBox.dataLen;
                            std::swap(boxes[iter] -> data,localBox.data);
                            boxes[iter] -> releaseAftrLdng();

                            localBox.dataLen = 0;
                            cnt = 0;
                            break;
                        }
                        std::this_thread::sleep_for(std::chrono::milliseconds(10));
                    }
                }
            }
            filtersLoaded--;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}