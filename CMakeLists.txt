# ==============================================================================
# MAIN PROJECT BUILD SCRIPT (./CMakeLists.txt)
# SYSTEM: ESP-IDF V5.x | 100% Standard ohne blockierende Extra-Pfade
# ==============================================================================
cmake_minimum_required(VERSION 3.16)

set(PARTITION_TABLE_CSV "${CMAKE_CURRENT_SOURCE_DIR}/partitions.csv")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(WoMo_Slave_Template)


