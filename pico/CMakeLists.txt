cmake_minimum_required(VERSION 3.13)
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)
project(sonar_pico C CXX ASM)
pico_sdk_init()

# Pads toggle LEDs (no USB)
# add_executable(buttons buttons.c)
# target_link_libraries(buttons pico_stdlib)
# pico_add_extra_outputs(buttons)

# Pads as a USB MIDI controller
add_executable(pads_midi pads_midi.c usb_descriptors.c)
target_include_directories(pads_midi PRIVATE ${CMAKE_CURRENT_LIST_DIR}) #finds tusb_config.h
target_link_libraries(pads_midi pico_stdlib tinyusb_device)
pico_add_extra_outputs(pads_midi)
