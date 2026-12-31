
cmake_minimum_required(VERSION 3.20)

# 不使用 CMake 原生 C 编译器
project(cmake-keil51-module-timer-encapsulation-application C)
# ==========================================
# 1. Keil C51 配置
# ==========================================

set(KEIL_C51_BIN
        "C:/Keil_v5/C51/BIN"
        CACHE PATH "Keil C51 binary directory"
)

set(C51_COMPILER "${KEIL_C51_BIN}/C51.exe")
set(BL51_LINKER   "${KEIL_C51_BIN}/BL51.exe")
set(OH51_TOOL     "${KEIL_C51_BIN}/OH51.exe")

foreach(TOOL ${C51_COMPILER} ${BL51_LINKER} ${OH51_TOOL})
    if(NOT EXISTS "${TOOL}")
        message(FATAL_ERROR "Keil tool not found: ${TOOL}")
    endif()
endforeach()

# ==========================================
# 2. STC89C52 配置
# ==========================================

set(STC_PORT "COM5" CACHE STRING "STC MCU serial port")

set(STC_PROTOCOL "stc89" CACHE STRING "STC protocol")

# Keil 自带头文件目录 + 项目头文件目录
set(C51_INCLUDE_DIRS
        "${CMAKE_SOURCE_DIR}/include"
        "${KEIL_C51_BIN}/../INC"
)

# ==========================================
# 3. 项目源文件
# ==========================================
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
        RELATIVE "${CMAKE_SOURCE_DIR}"
        "${CMAKE_SOURCE_DIR}/src/*.c"
)

# ==========================================
# CLion IDE 代码分析配置
# ==========================================

add_library(ide_model OBJECT EXCLUDE_FROM_ALL
        ${SOURCES}
)

target_include_directories(ide_model PRIVATE
        "${CMAKE_SOURCE_DIR}/include"
        "${CMAKE_SOURCE_DIR}/include/MCU"
        "${KEIL_C51_BIN}/../INC"
)

# ==========================================
# 4. 输出目录
# ==========================================

set(OUTPUT_DIR "${CMAKE_BINARY_DIR}/output")

file(MAKE_DIRECTORY "${OUTPUT_DIR}")

# 自动收集头文件作为依赖
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/include/*.h"
        "${CMAKE_SOURCE_DIR}/include/*.H"
        "${CMAKE_SOURCE_DIR}/src/*.h"
        "${CMAKE_SOURCE_DIR}/src/*.H"
)

# 将 include 路径转换成 Keil 的逗号分隔格式
string(JOIN "," C51_INCLUDE_PATHS ${C51_INCLUDE_DIRS})

# ==========================================
# 5. C51 编译
# ==========================================

set(OBJ_FILES)

foreach(SOURCE IN LISTS SOURCES)

    # 将路径分隔符替换成下划线
    string(REPLACE "/" "_" OBJ_NAME "${SOURCE}")

    # 去除 .c 后缀
    string(REGEX REPLACE "\\.c$" "" OBJ_NAME "${OBJ_NAME}")

    set(OBJ_FILE "${OUTPUT_DIR}/${OBJ_NAME}.obj")

    add_custom_command(
            OUTPUT "${OBJ_FILE}"

            COMMAND "${C51_COMPILER}"
            "${CMAKE_SOURCE_DIR}/${SOURCE}"
            "OBJECT(${OBJ_NAME}.obj)"
            "INCDIR(${C51_INCLUDE_PATHS})"
            "NOPRINT" #屏蔽.LST文件

            DEPENDS
            "${CMAKE_SOURCE_DIR}/${SOURCE}"
            ${HEADERS}

            WORKING_DIRECTORY "${OUTPUT_DIR}"

            COMMENT "C51 compiling: ${SOURCE}"

            VERBATIM
    )

    list(APPEND OBJ_FILES "${OBJ_FILE}")

endforeach()

# ==========================================
# 6. BL51 链接
# ==========================================

set(ABS_FILE "${OUTPUT_DIR}/${PROJECT_NAME}.abs")

# BL51 命令文件
set(LINKER_FILE "${OUTPUT_DIR}/linker.lin")

set(LINKER_OBJECTS "")

foreach(OBJ IN LISTS OBJ_FILES)

    get_filename_component(OBJ_NAME "${OBJ}" NAME)

    if(LINKER_OBJECTS STREQUAL "")
        set(LINKER_OBJECTS "${OBJ_NAME}")
    else()
        string(APPEND LINKER_OBJECTS ",${OBJ_NAME}")
    endif()

endforeach()

file(WRITE "${LINKER_FILE}"
        "${LINKER_OBJECTS}\nTO ${PROJECT_NAME}.abs\n"
)

add_custom_command(
        OUTPUT "${ABS_FILE}"

        COMMAND "${BL51_LINKER}"
        "@${LINKER_FILE}"

        DEPENDS ${OBJ_FILES} "${LINKER_FILE}"

        WORKING_DIRECTORY "${OUTPUT_DIR}"

        COMMENT "BL51 linking"

        VERBATIM
)

# ==========================================
# 7. OH51 生成 HEX
# ==========================================

set(HEX_FILE "${OUTPUT_DIR}/${PROJECT_NAME}.hex")

add_custom_command(
        OUTPUT "${HEX_FILE}"

        COMMAND "${OH51_TOOL}"
        "${PROJECT_NAME}.abs"

        DEPENDS "${ABS_FILE}"

        WORKING_DIRECTORY "${OUTPUT_DIR}"

        COMMENT "OH51 generating HEX"

        VERBATIM
)

# ==========================================
# 8. 编译目标
# ==========================================

add_custom_target(firmware ALL
        DEPENDS "${HEX_FILE}"
)

# ==========================================
# 9. STC-GAL 烧录目标
# ==========================================

find_program(STCGAL_EXECUTABLE
        NAMES stcgal stcgal.exe
)

if(NOT STCGAL_EXECUTABLE)

    message(WARNING "stcgal not found. Flash target unavailable.")

else()

    add_custom_target(flash

            COMMAND "${STCGAL_EXECUTABLE}"
            -P "${STC_PROTOCOL}"
            -p "${STC_PORT}"
            "${HEX_FILE}"

            DEPENDS "${HEX_FILE}"

            COMMENT "Flashing STC89C52 on ${STC_PORT}"

            VERBATIM
    )

endif()

message(STATUS "Keil C51: ${C51_COMPILER}")
message(STATUS "STC protocol: ${STC_PROTOCOL}")
message(STATUS "STC port: ${STC_PORT}")
message(STATUS "Output: ${OUTPUT_DIR}")
