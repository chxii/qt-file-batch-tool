cmake_minimum_required(VERSION 3.16)
project(QtFileBatchTool VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/FileTreePanel.cpp
    src/OperationPanel.cpp
    src/PreviewPanel.cpp
    src/BatchWorker.cpp
)

set(HEADERS
    src/MainWindow.h
    src/FileTreePanel.h
    src/OperationPanel.h
    src/PreviewPanel.h
    src/BatchWorker.h
    src/RenameRule.h
    src/FileOperation.h
    src/AppStyle.h
)

add_executable(QtFileBatchTool ${SOURCES} ${HEADERS})

target_link_libraries(QtFileBatchTool PRIVATE Qt6::Widgets)

if(WIN32)
    set_target_properties(QtFileBatchTool PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
