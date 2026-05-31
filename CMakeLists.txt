cmake_minimum_required(VERSION 4.0)
project(DataLineV2)

set(CMAKE_CXX_STANDARD 20)

add_executable(DataLineV2 main.cpp
        SeparatorClass.cpp
        SeparatorClass.h
        setLimit.h

        ManagerClass.cpp
        ManagerClass.h

        MergeSortedClass.cpp
        MergeSortedClass.h
        ConfigClass.cpp
        ConfigClass.h
        techOps.h
        techOps.cpp
        container.h
        NewReaderClass.cpp
        NewReaderClass.h
        BuffersPullClass.cpp
        BuffersPullClass.h
        FilterClass.cpp
        FilterClass.h
        BoxesPullClass.cpp
        BoxesPullClass.h
        TelemetryClass.cpp
        TelemetryClass.h
        SortedWriterClass.cpp
        SortedWriterClass.h
        ControllerClass.cpp
        ControllerClass.h
        #test.cpp
)

target_link_options(DataLineV2 PRIVATE -static-libstdc++ -static-libgcc)


add_custom_command(
        TARGET DataLineV2
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:DataLineV2>/input"
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:DataLineV2>/tech"
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:DataLineV2>/output"
)