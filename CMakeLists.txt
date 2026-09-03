cmake_minimum_required(VERSION 3.25)
project(OpencvStudy VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MDd")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MD")

set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O2")

if(MSVC)
    message(STATUS "Using MSVC compiler")
    add_compile_options(
        /utf-8 # Set source file character set to UTF-8
        /EHsc # Enable C++ exception handling
    )
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Od")
else()
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O0")
endif()

configure_file(
    ${PROJECT_SOURCE_DIR}/config/config.h.in
    ${PROJECT_SOURCE_DIR}/config/config.h
    @ONLY
)

include_directories(
    ${PROJECT_SOURCE_DIR}/config
)

find_package(GTest CONFIG REQUIRED)
find_package(plog CONFIG REQUIRED)
find_package(OpenCV REQUIRED)
message("OpenCV_INCLUDE_DIRS: ${OpenCV_INCLUDE_DIRS}")
message("OpenCV_LIBS: ${OpenCV_LIBS}")

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

add_subdirectory(src)
