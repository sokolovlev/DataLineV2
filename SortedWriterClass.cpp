
#include "SortedWriterClass.h"


SortedWriterClass::SortedWriterClass(std::vector<std::unique_ptr<BoxStruct>>& inBoxes,
                                    const BoxesPullClass& inBoxPull, const ConfigClass& inConfig)
    : outFileNum(0)
    , isRunning(true)

    , boxPull(inBoxPull)
    , boxes(inBoxes)

    , config(inConfig)
    , bufSize(config.getBufSize())
{}

void SortedWriterClass::write()
{
    std::filesystem::path firstPath(techOps::techDir);
    std::string lastPath(techOps::kEndNameForSeparated + std::to_string(outFileNum++));

    std::filesystem::path outPath = firstPath / lastPath;
    std::ofstream file(outPath);

    int takenUnits = 0;
    int iter = 0;

    const size_t boxCnt = boxPull.boxesValue;           //number of boxes

    std::vector<uint64_t> sorted(bufSize);
    while (isRunning)
    {
        if (iter < boxCnt)
            iter++;
        else
            iter = 0;

        BoxStruct& box = *boxes[iter];

        if (box.try_lock_for_unLoading() == true)
        {
            size_t size = box.size;
            size_t dataLen = box.dataLen;

            if (takenUnits + dataLen <= bufSize)
            {
                std::vector<uint64_t> temp(size);
                std::swap(box.data,temp);
                box.dataLen = 0;
                box.releaseAftrUnLdng();

                std::move(temp.begin(), temp.end(), sorted.begin() + takenUnits);
                takenUnits += dataLen;
            }
            else
            {
                std::vector<uint64_t> temp(size);
                std::swap(box.data,temp);
                box.dataLen = 0;
                box.releaseAftrUnLdng();

                std::ranges::sort(sorted.begin(), sorted.begin() + takenUnits);
                for (size_t w = 0; w < takenUnits; w++)
                {
                    file << sorted[w];
                    if (w < takenUnits - 1)
                        file << ',';
                }
                file.close();

                lastPath = techOps::kEndNameForSeparated + std::to_string(outFileNum++);
                outPath = firstPath / lastPath;

                file.open(outPath);

                std::move(temp.begin(), temp.begin() + dataLen, sorted.begin());
                takenUnits = dataLen;
            }
        }
    }

}