cmake_minimum_required(VERSION 3.18)
project(ROI_Image)

set(CMAKE_CXX_STANDARD 20)
set(TARGET roi_image)

list(APPEND SOURCES
	src/main.cpp)

find_package( OpenCV REQUIRED )
include_directories( ${OpenCV_INCLUDE_DIRS} )

add_executable(${TARGET} ${SOURCES})

target_link_libraries( ${TARGET} ${OpenCV_LIBS} )

install(TARGETS ${TARGET}
        DESTINATION bin
        )

