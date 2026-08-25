cmake_minimum_required(VERSION 3.26)

# Target platform
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# AVR toolchain
set(AVR_GCC
    "C:/Users/CryosArtic/AppData/Local/Arduino15/packages/arduino/tools/avr-gcc/7.3.0-atmel3.6.1-arduino7/bin/avr-gcc.exe"
    CACHE FILEPATH "AVR GCC compiler"
)

set(AVR_OBJCOPY
    "C:/Users/CryosArtic/AppData/Local/Arduino15/packages/arduino/tools/avr-gcc/7.3.0-atmel3.6.1-arduino7/bin/avr-objcopy.exe"
    CACHE FILEPATH "AVR objcopy tool"
)

set(AVRDUDE
    "C:/Users/CryosArtic/AppData/Local/Arduino15/packages/arduino/tools/avrdude/8.0.0-arduino1/bin/avrdude.exe"
    CACHE FILEPATH "avrdude executable"
)

set(AVRDUDE_CONF
    "C:/Users/CryosArtic/AppData/Local/Arduino15/packages/arduino/tools/avrdude/8.0.0-arduino1/etc/avrdude.conf"
    CACHE FILEPATH "avrdude configuration file"
)

set(CMAKE_C_COMPILER "${AVR_GCC}")

# set the project name
# project(FreeRTOS_ATmega328P C)
project(main C)

set(MCU atmega328p)
set(F_CPU 8000000UL)

set(FREERTOS_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source")
set(FREERTOS_PORT_DIR "${FREERTOS_SOURCE_DIR}/portable/GCC/ATMega328")

add_executable(main
    main.c
    "${FREERTOS_SOURCE_DIR}/list.c"
    "${FREERTOS_SOURCE_DIR}/tasks.c"
    "${FREERTOS_PORT_DIR}/port.c"
)

# Generate main.elf instead of the default executable name
set_target_properties(main PROPERTIES
    OUTPUT_NAME "main"
    SUFFIX ".elf"
)

target_include_directories(main PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${FREERTOS_SOURCE_DIR}/include"
    "${FREERTOS_PORT_DIR}"
)

target_compile_definitions(main PRIVATE
    F_CPU=${F_CPU}
)

target_compile_options(main PRIVATE
    -w
    -Os
    -mmcu=${MCU}
    -fuse-linker-plugin
)

target_link_options(main PRIVATE
    -w
    -Os
    -mmcu=${MCU}
    -fuse-linker-plugin
    -Wl,--gc-sections
)

# Convert main.elf to Intel HEX format
add_custom_command(
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/main.hex"
    COMMAND "${AVR_OBJCOPY}"
            -O ihex
            "$<TARGET_FILE:main>"
            "${CMAKE_CURRENT_BINARY_DIR}/main.hex"
    DEPENDS main
    COMMENT "Creating main.hex"
    VERBATIM
)

add_custom_target(hex ALL
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/main.hex"
)

# Flash the ATmega328P using avrdude
add_custom_target(flash
    COMMAND "${AVRDUDE}"
            "-C${AVRDUDE_CONF}"
            -v
            -p${MCU}
            -cstk500v1
            -PCOM11
            -b19200
            "-Uflash:w:${CMAKE_CURRENT_BINARY_DIR}/main.hex:i"
    DEPENDS hex
    COMMENT "Flashing ${CMAKE_CURRENT_BINARY_DIR}/main.hex to ${MCU}"
    VERBATIM
)

# ------------------------------------------------------------------------------
# CLEANUP TARGETS
# ------------------------------------------------------------------------------

# 1. Tell standard 'clean' target to purge .elf and .hex files
set_property(DIRECTORY PROPERTY
    ADDITIONAL_CLEAN_FILES
    "${CMAKE_CURRENT_BINARY_DIR}/main.elf"
    "${CMAKE_CURRENT_BINARY_DIR}/main.hex"
)

# 2. Custom target to clean binaries, object files, and CMake cache folders
add_custom_target(deep_clean
    # Remove *.elf, *.hex, and object files
    COMMAND ${CMAKE_COMMAND} -E rm -f
        "${CMAKE_CURRENT_BINARY_DIR}/main.elf"
        "${CMAKE_CURRENT_BINARY_DIR}/main.hex"
        "${CMAKE_CURRENT_BINARY_DIR}/*.o"
    # Remove internal build directories
    COMMAND ${CMAKE_COMMAND} -E rm -rf
        "${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles"
    COMMENT "Cleaning output binaries (*.elf, *.hex, *.o) and CMakeFiles..."
)