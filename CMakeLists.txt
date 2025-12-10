cmake_minimum_required(VERSION 3.13...3.27)

# initialize the SDK based on PICO_SDK_PATH
# note: this must happen before project()
include(pico-sdk/pico_sdk_init.cmake)

project(pico_gpio)

# initialize the Raspberry Pi Pico SDK
pico_sdk_init()

add_executable(pico_gpio main.c)

target_link_libraries(pico_gpio pico_stdlib)

pico_enable_stdio_usb(pico_gpio 1)

pico_enable_stdio_uart(pico_gpio 0)

pico_add_extra_outputs(pico_gpio)

