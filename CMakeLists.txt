# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(animal_classification)

target_sources(app PRIVATE 
                src/main.cpp
                src/input_data.cpp
                src/animal_classification.cpp
                )

if(CONFIG_ETHOS_U)
   target_sources(app PRIVATE model/compiled_model/vela_model_data.cc)
else()
   target_sources(app PRIVATE model/model_data.cc)
endif()

file(GLOB app_sources src/*)
target_sources(app PRIVATE ${app_sources})

target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/inc)