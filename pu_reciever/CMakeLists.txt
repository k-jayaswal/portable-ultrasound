# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico2 CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(pu_reciever C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(pu_reciever pu_reciever.c )

pico_set_program_name(pu_reciever "pu_reciever")
pico_set_program_version(pu_reciever "0.1")

# Generate PIO header
# CHANGE: ultrasound.pio (TX pulse + ADC capture programs) replaces the unused blink.pio template
pico_generate_pio_header(pu_reciever ${CMAKE_CURRENT_LIST_DIR}/ultrasound.pio)

# Modify the below lines to enable/disable output over UART/USB
# CHANGE: USB CDC stdio enabled (the board's USB-C connects to the RP2354A USB pins) for status
#         printf()s. UART stays off: GPIO0/1 are ADC data lines on this board.
pico_enable_stdio_uart(pu_reciever 0)
pico_enable_stdio_usb(pu_reciever 1)

# Add the standard library to the build
target_link_libraries(pu_reciever
        pico_stdlib)

# Add the standard include files to the build
target_include_directories(pu_reciever PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

# Add any user requested libraries
# CHANGE: hardware_i2c removed (DAC is bit-banged, see pu_reciever.c change 7);
#         hardware_dma (ADC capture), hardware_spi (LCD) and hardware_adc (battery) added.
target_link_libraries(pu_reciever
        hardware_pio
        hardware_clocks
        hardware_dma
        hardware_spi
        hardware_adc
        )

pico_add_extra_outputs(pu_reciever)

