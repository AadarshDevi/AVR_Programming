cmake_minimum_required(VERSION 4.3)
project(WaterLevelDetectionSystem C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(WaterLevelDetectionSystem main.c)
target_include_directories(WaterLevelDetectionSystem PRIVATE
        "C:/Users/CryosArtic/AppData/Local/Arduino15/packages/arduino/tools/avr-gcc/7.3.0-atmel3.6.1-arduino7/avr/include"
)