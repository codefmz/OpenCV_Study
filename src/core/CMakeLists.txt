file(GLOB SRC "./*.cpp")
add_executable(core ${SRC})
target_link_libraries(core PUBLIC utils GTest::gtest GTest::gtest_main opencv_core opencv_highgui)
add_definitions(-DRES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/res")