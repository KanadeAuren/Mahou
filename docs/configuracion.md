# Configuracion del proyecto

## Entorno
- Sistema operativo: Windows 11
- Editor: Visual Studio Code
- Compilador: GCC mediante el uso de MSYS2 UCRT64
- Compilación: CMake y Ninja.
- Biblioteca: SFML 3.0.1
- Arte: Aseprite
- Control de versiones: Git


## Ubicaciones en el equipo
- Proyecto: X:\Proyectos\Mahou
- Herramientas: X:\msys64\ucrt64\bin

## Configuracion
Desde la carpeta del proyecto:

    cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug

Requiere las herramientas disponibles en PATH.
La primera configuración necesita internet para descargar dependencias.

## Compilacion

    cmake --build build --parallel 4

## Ejecutacion

    .\build\bin\Mahou.exe

## Estado visualizado
El programa abre una ventana titulada Mahou y dibuja un círculo rosa en un fondo morado oscuro.