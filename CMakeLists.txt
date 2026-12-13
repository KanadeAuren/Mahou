cmake_minimum_required(VERSION 3.28)

project(Mahou LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Ubicación del ejecutable
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# Compilar las bibliotecas de SFML dentro del ejecutable
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

# Componentes a utilizar
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)

# Descargar una versión fija de SFML
include(FetchContent)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.1
    GIT_SHALLOW ON
)

FetchContent_MakeAvailable(SFML)

# Archivos del programa
add_executable(Mahou
    src/main.cpp
    src/ControlJuego.cpp
    src/Entrada.cpp
    src/Entidades.cpp
    src/combate.cpp
    src/Presentacion.cpp
    src/Historial.cpp
    src/Configuracion.cpp
    src/Audio.cpp
)

# Estándar a usar de C++
target_compile_features(Mahou PRIVATE cxx_std_17)

# Bibliotecas que utiliza el programa
target_link_libraries(Mahou PRIVATE
    SFML::Graphics
    SFML::Audio
)

