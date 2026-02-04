file(GLOB SRC "./*.cpp")
add_library(helloCv STATIC ${SRC})
target_link_libraries(helloCv gtest opencv_core opencv_highgui)
target_compile_definitions(helloCv PUBLIC RES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/res")