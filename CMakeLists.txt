cmake_minimum_required(VERSION 3.27)

project(hypractive
    DESCRIPTION "hypractive plugin for Hyprland"
    VERSION 0.1
)

set(CMAKE_CXX_STANDARD 23)

add_library(hypractive SHARED main.cpp dotDeco.cpp DotPassElement.cpp)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(hypractive PRIVATE -fno-gnu-unique)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(deps REQUIRED IMPORTED_TARGET
    hyprland
    libdrm
    libinput
    libudev
    pangocairo
    pixman-1
    wayland-server
    xkbcommon
)
target_link_libraries(hypractive PRIVATE rt PkgConfig::deps)

install(TARGETS hypractive)
