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
#
# GIT_TAG запинен на коммит da3e9958 (HEAD community на момент сборки):
# плавающая ветка не даёт воспроизводимой сборки — HEAD может сломать нас
# в любой момент, как это произошло с requires-clause в RE/msvc/memory.h.
include(FetchContent)
FetchContent_Declare(
        CommonLibF4
        GIT_REPOSITORY https://github.com/Ryan-rsm-McKenzie/CommonLibF4.git
        GIT_TAG        da3e99588ac9b688ed8474736b6bbc0e0ead4f4c
        SOURCE_SUBDIR  CommonLibF4
)
FetchContent_MakeAvailable(CommonLibF4)

# WORKAROUND: в CommonLibF4 community в RE/msvc/memory.h (строки 273 и 487,
# конструкторы "3c") в requires-clause используется trait-ТИП
# std::is_lvalue_reference<deleter_type> вместо ЗНАЧЕНИЯ
# std::is_lvalue_reference_v<deleter_type>. Это невалидный C++
# (g++: "expected primary-expression before '&&'"; MSVC 19.44: C3878
# "unexpected token '&&' following 'simple-type-specifier'" + C2059),
# срабатывает при инстанцировании RE::msvc::unique_ptr из PCH библиотеки.
# Латаем скачанный исходник в фазе конфигурирования, до компиляции PCH.
# Замена идемпотентна (после правки паттерн в файле не встречается) и
# точна (вариант с "_v" не матчится — заменяем текст без суффикса _v).
file(READ "${commonlibf4_SOURCE_DIR}/CommonLibF4/include/RE/msvc/memory.h" _clf4_memory)
string(REPLACE
        "std::is_lvalue_reference<deleter_type>"
        "std::is_lvalue_reference_v<deleter_type>"
        _clf4_memory
        "${_clf4_memory}")
file(WRITE "${commonlibf4_SOURCE_DIR}/CommonLibF4/include/RE/msvc/memory.h" "${_clf4_memory}")
unset(_clf4_memory)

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
