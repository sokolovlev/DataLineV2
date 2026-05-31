//
// Created by Lev on 24.05.2026.
//

#include "ControllerClass.h"


ControllerClass::ControllerClass(const ConfigClass& inConfig)
    : config(inConfig)
    , filtersLoaded(0)
    , globalEndOfFile(false)
{}

void ControllerClass::run()
{
    BuffersPullClass buffersPull(config,globalEndOfFile);
    BoxesPullClass boxesPull(config, globalEndOfFile);

    buffers = buffersPull.getBuffers();
    boxes = boxesPull.getBoxes();

    FilterClass filter(config,buffers -> buffers,boxes);


    if (filtersLoaded == readerValue)
    {
        std::unique_ptr<std::thread> = std::make_unique<std::thread>();
        newThread = std::make_unique<std::thread>(myFunc, a, b);
        filters.push_back()

    }

}