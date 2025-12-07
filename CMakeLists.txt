cmake_minimum_required(VERSION 3.17)

set(PROJECT_NAME List)
project(${PROJECT_NAME})

set(application ListApplication)
set(library ListLibrary)


set(CMAKE_CONFIGURATION_TYPES "Debug;Release" CACHE STRING "Configs" FORCE)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/listLib)

add_subdirectory(example)
add_subdirectory(listLib)
add_subdirectory(gtest)
add_subdirectory(test)