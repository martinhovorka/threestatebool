#
# This file is part of ThreeStateBool.
#
# ThreeStateBool - Safe Boolean for C/C++
# Martin Hovorka (hovorka.martin@protonmail.com)
#
# ThreeStateBool is free software: you can redistribute it and/or modify it under the
# terms of the GNU General Public License as published by the Free Software
# Foundation, either version 3 of the License, or (at your option) any later
# version.
#
# ThreeStateBool is distributed in the hope that it will be useful, but WITHOUT ANY
# WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
# A PARTICULAR PURPOSE.  See the GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License along with
# ThreeStateBool. If not, see <https://www.gnu.org/licenses/>.
#

cmake_minimum_required(VERSION 3.26)

set(CSW_PROJECT_NAME ThreeStateBool) 
set(CSW_PROJECT_NAME_LIB ${CSW_PROJECT_NAME}) 
set(CSW_PROJECT_NAME_TEST ${CSW_PROJECT_NAME}_test.bin) 

project(${CSW_PROJECT_NAME}
    VERSION 1.0.0.1
    DESCRIPTION "Safe Boolean for C/C++"
    HOMEPAGE_URL https://gitlab.com/hovorka.martin/ThreeStateBool
    LANGUAGES C
)

enable_language(C)

set(CMAKE_EXPORT_COMPILE_COMMANDS
    ON
)

if(NOT DEFINED INSTALL_PREFIX)
    set(CMAKE_INSTALL_PREFIX
        ${CMAKE_CURRENT_LIST_DIR}/artifacts
    )
else()
    set(CMAKE_INSTALL_PREFIX
        ${INSTALL_PREFIX}
    )
endif()

if(NOT DEFINED BUILD_TYPE)
    set(CMAKE_BUILD_TYPE
        Release
    )
else()
    set(CMAKE_BUILD_TYPE
        ${BUILD_TYPE}
    )
endif()

set(CMAKE_C_FLAGS 
    "-Wall -Wextra -Wpedantic -std=c99"
)

set(CMAKE_C_FLAGS_DEBUG 
    "-O0 -g3"
)

set(CMAKE_C_FLAGS_RELEASE
    "-O3 -g0 -s"
)

set(CMAKE_C_FLAGS_RELWITHDEBINFO 
    "-O2 -g"
)

set(CMAKE_C_FLAGS_MINSIZEREL
    "-Os -g0 -s"
)

add_library(
    ${CSW_PROJECT_NAME_LIB}
    STATIC
        src/ThreeStateBool.c
)

set_target_properties(
    ${CSW_PROJECT_NAME_LIB}
    PROPERTIES 
        PUBLIC_HEADER src/ThreeStateBool.h
)

install(TARGETS ${CSW_PROJECT_NAME_LIB})

find_package(cmocka)

if (${cmocka_FOUND})

    enable_testing()

    add_executable(
        ${CSW_PROJECT_NAME_TEST} 
        test/ThreeStateBoolTest.c
    )

    target_include_directories(
        ${CSW_PROJECT_NAME_TEST}
        AFTER PUBLIC 
            src
            cmocka::cmocka
    )

    target_link_libraries(
        ${CSW_PROJECT_NAME_TEST} 
        ${CSW_PROJECT_NAME_LIB}
        cmocka::cmocka
    )

    add_test(
        NAME "${CSW_PROJECT_NAME} unit tests"
        COMMAND ${CMAKE_CURRENT_LIST_DIR}/build/${CSW_PROJECT_NAME_TEST}
    )

else ()

    message(WARNING "Could not locate cmocka - unit test skipped")

endif ()

