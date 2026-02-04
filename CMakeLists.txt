cmake_minimum_required(VERSION 3.10)
project(OpencvStudy VERSION 1.0.0)

if (CMAKE_BUILD_TYPE MATCHES Debug)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g3")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

configure_file(
    ${PROJECT_SOURCE_DIR}/config/config.h.in
    ${PROJECT_SOURCE_DIR}/config/config.h
    @ONLY
)

include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/config
)

link_directories(
    ${PROJECT_SOURCE_DIR}/lib
)

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

find_package(OpenCV REQUIRED)
message("OpenCV_INCLUDE_DIRS: ${OpenCV_INCLUDE_DIRS}")
message("OpenCV_LIBS: ${OpenCV_LIBS}")

add_subdirectory(src)
add_executable(ocs main.cpp)
target_link_libraries(ocs gtest opencv_core opencv_highgui)
target_link_libraries(ocs
    -Wl,--whole-archive
    core
    -Wl,--no-whole-archive
)