cmake_minimum_required(VERSION 3.22)
project(HMD_F4SE LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Зависимости (включая CommonLibF4) предоставляются через vcpkg.
# Убедитесь, что CMAKE_TOOLCHAIN_FILE указывает на vcpkg.cmake
# (это будет сделано в workflow-файле GitHub Actions).

# Цель CommonLibF4::CommonLibF4 становится доступной благодаря vcpkg.
# Если vcpkg по какой-то причине не найдёт её, CMake выдаст ошибку
# на этапе линковки, но это будет явная ошибка конфигурации.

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

# Экспорт F4SEPlugin_Query/F4SEPlugin_Load через dllexport в main.cpp —
# .def-файл не нужен.
target_compile_definitions(HMD_F4SE PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
set_target_properties(HMD_F4SE PROPERTIES
        OUTPUT_NAME "HMD_F4SE"
        SUFFIX ".dll"
)
set_target_properties(HMD_F4SE PROPERTIES
        OUTPUT_NAME "HMD_F4SE"
        SUFFIX ".dll"
)
