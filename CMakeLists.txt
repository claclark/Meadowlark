cmake_minimum_required(VERSION 3.15)
project(meadowlark)

find_package(Python REQUIRED COMPONENTS Interpreter Development)
find_package(pybind11 REQUIRED)

include_directories(${CMAKE_SOURCE_DIR}/../Cottontail)
set(COTTONTAIL_BIN ${CMAKE_SOURCE_DIR}/../Cottontail/bazel-bin)
link_directories(${COTTONTAIL_BIN}/src)

pybind11_add_module(_meadowlark meadowlark/bindings.cpp)
# Bazel builds the monitor dependencies separately from libcottontail.so.
target_link_libraries(_meadowlark PRIVATE cottontail
    ${COTTONTAIL_BIN}/monitor/libmonitor.a
    ${COTTONTAIL_BIN}/monitor/libignore.a
    ${COTTONTAIL_BIN}/third_party/efsw/libefsw.a
)

set_target_properties(_meadowlark PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/meadowlark
)
