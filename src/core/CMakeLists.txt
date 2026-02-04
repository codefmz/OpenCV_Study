file(GLOB SRC "./*.cpp")
add_library(core STATIC ${SRC})
target_link_libraries(core utils gtest opencv_core opencv_highgui)