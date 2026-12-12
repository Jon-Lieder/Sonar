cmake_minimum_required(VERSION 3.13)
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)
project(sonar_pico C CXX ASM)
pico_sdk_init()

add_executable(led_test led_test.c)
target_link_libraries(led_test pico_stdlib)
pico_add_extra_outputs(led_test)

#add_executable(buttons buttons.c)
#target_link_libraries(buttons pico_stdlib)
#pico_add_extra_outputs(buttons)
