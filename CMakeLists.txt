# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)
FPICO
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
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

# Use a local kernel if present, otherwise use the assignment's FREERTOS_PATH.
if (NOT FREERTOS_KERNEL_PATH)
    if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/FreeRTOS-Kernel")
        set(FREERTOS_KERNEL_PATH "${CMAKE_CURRENT_LIST_DIR}/FreeRTOS-Kernel")
    elseif (DEFINED ENV{FREERTOS_PATH})
        file(TO_CMAKE_PATH "$ENV{FREERTOS_PATH}" FREERTOS_KERNEL_PATH)
    else()
        set(FREERTOS_KERNEL_PATH "${CMAKE_CURRENT_LIST_DIR}/../FreeRTOS-LTS/FreeRTOS/FreeRTOS-Kernel")
    endif()
endif()
# This import selects the RP2040 or RP2350 port using the SDK platform.
include("${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake")

project(assignment3 C CXX ASM)

include_directories(include)


# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(${PROJECT_NAME}
    src/main.c
    src/utils/traces/traces.c
    src/utils/delay.c
    src/utils/policies/srp/srp.c
    src/utils/data_types/stack.c
    )

# Add this line to include the directory containing lwipopts.h
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/include)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/config)

# pull in common dependencies
target_link_libraries(${PROJECT_NAME}
    pico_stdlib 
	pico_cyw43_arch_none 
    FreeRTOS-Kernel 
    FreeRTOS-Kernel-Heap4
)


if (PICO_CYW43_SUPPORTED)
    target_link_libraries(${PROJECT_NAME}
                            pico_cyw43_arch_none
                            FreeRTOS-Kernel 
                            FreeRTOS-Kernel-Heap4)
                            #picow_access_point_poll
                            #picow_access_point_background
                            #pico_cyw43_arch_lwip_threadsafe_background)
endif()

pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)


# create map/bin/hex file etc.
pico_add_extra_outputs(${PROJECT_NAME})
