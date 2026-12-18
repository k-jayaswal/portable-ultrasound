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

# CHANGE: system clock raised from 150 MHz to 250 MHz so the ADC can be clocked at
#         clk_sys / 6 = 41.67 MSPS (>= 41 MSPS requested).
#   PLL_SYS: 12 MHz XOSC x 125 = 1500 MHz VCO (750..1600 MHz allowed) / 6 / 1 = 250 MHz.
#   250 MHz is above the RP2350's 150 MHz rating, so the core regulator is raised to 1.20 V
#   (SDK runtime_init_clocks does this before switching clk_sys; 1.20 V is inside the range the
#   regulator allows without unlocking, max 1.30 V).
target_compile_definitions(pu_reciever PRIVATE
        SYS_CLK_HZ=250000000
        PLL_SYS_VCO_FREQ_HZ=1500000000
        PLL_SYS_POSTDIV1=6
        PLL_SYS_POSTDIV2=1
        SYS_CLK_VREG_VOLTAGE_AUTO_ADJUST=1
        SYS_CLK_VREG_VOLTAGE_MIN=VREG_VOLTAGE_1_20
        )

# CHANGE: run the whole program from SRAM. The image is copied from flash before the clocks are
#   raised; afterwards flash is never read, so the 250 MHz clk_sys does not overclock the flash
#   interface (its divider is left at the boot ROM setting), and code timing has no XIP cache misses.
pico_set_binary_type(pu_reciever copy_to_ram)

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

