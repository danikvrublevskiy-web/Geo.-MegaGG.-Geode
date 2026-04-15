cmake_minimum_required(VERSION 3.25)

project(AndroidCheatPack)

find_package(Geode REQUIRED)

add_library(${PROJECT_NAME} SHARED main.cpp)

# Support for C++20
set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)

# Android Support for armv7 and arm64
if(ANDROID)
    set(CMAKE_ANDROID_ARCH_ABI "armeabi-v7a" "arm64-v8a")
endif()

setup_geode_mod(${PROJECT_NAME})