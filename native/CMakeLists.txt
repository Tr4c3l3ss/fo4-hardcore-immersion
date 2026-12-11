cmake_minimum_required(VERSION 3.22)
project(HMD_F4SE LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# CommonLibF4 (ветка community) — реальная библиотека лежит в субдиректории
# CommonLibF4/ корня репозитория; корень же — umbrella-проект (F4SEStub,
# AddressLibGen, Tests и т.п.), который через FetchContent собирать нельзя.
# SOURCE_SUBDIR указывает CMake конфигурировать именно субдиректорию
# библиотеки: там создаются цели CommonLibF4 и CommonLibF4::CommonLibF4.
#
# Зависимости библиотеки (boost-stl-interfaces, fmt, rsm-mmio, spdlog)
# предоставляет vcpkg через native/vcpkg.json (manifest mode).
include(FetchContent)
FetchContent_Declare(
        CommonLibF4
        GIT_REPOSITORY https://github.com/Ryan-rsm-McKenzie/CommonLibF4.git
        GIT_TAG        community
        SOURCE_SUBDIR  CommonLibF4
)
FetchContent_MakeAvailable(CommonLibF4)

add_library(HMD_F4SE SHARED
        src/main.cpp
        src/settings.cpp
        src/hal_fo4.cpp
        src/camera.cpp
        src/lean.cpp
        src/inertia.cpp
        src/scaleform.cpp
        src/papyrus.cpp
)

target_include_directories(HMD_F4SE PRIVATE src)
target_link_libraries(HMD_F4SE PRIVATE CommonLibF4::CommonLibF4)

target_compile_definitions(HMD_F4SE PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
set_target_properties(HMD_F4SE PROPERTIES
        OUTPUT_NAME "HMD_F4SE"
        SUFFIX ".dll"
)
