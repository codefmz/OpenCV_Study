file(GLOB SRC "./*.cpp")

add_definitions(-DRES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/res")
add_definitions(-DTESS_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tessdata")

add_executable(ocr ${SRC})
target_link_libraries(ocr ${BASELIB} ${DEPENDENCIES})
install(DIRECTORY ${PROJECT_SOURCE_DIR}/build/Debug DESTINATION ${PROJECT_SOURCE_DIR}/bin)