# Configuración del proyecto

## Entorno comprobado

Comprobación del 19 de noviembre de 2026 desde PowerShell en Windows 11. La carpeta de trabajo es `X:\Proyectos\Mahou`.

| Herramienta | Versión | Ruta |
| --- | --- | --- |
| Git | 2.56.1 | `X:\msys64\usr\bin\git.exe` |
| CMake | 4.5.0 | `X:\msys64\ucrt64\bin\cmake.exe` |
| Ninja | 1.13.2 | `X:\msys64\ucrt64\bin\ninja.exe` |
| G++ de MSYS2 UCRT64 | 16.2.0 (Rev7) | `X:\msys64\ucrt64\bin\g++.exe` |
| GCC de MSYS2 UCRT64 | 16.2.0 | `X:\msys64\ucrt64\bin\gcc.exe` |

Estas herramientas se resolvieron desde `PATH`. G++ informó el objetivo `x86_64-w64-mingw32`. Visual Studio Code y Aseprite son el editor y la herramienta de arte del proyecto.

## Configuración

Desde la raíz del proyecto:

    cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug

`CMakeLists.txt` requiere CMake 3.28 o superior y C++17. Obtiene SFML 3.0.1 mediante Git con `FetchContent` y enlaza los componentes de gráficos y audio. La descarga requiere acceso a Internet si las fuentes de SFML aún no están disponibles localmente.

CMake configuró `Debug` con Ninja usando la carpeta `build/` existente y la copia local de SFML en `build/_deps/sfml-src`.

## Compilación

    cmake --build build --parallel 4

El comando terminó correctamente. Ninja informó que el objetivo estaba al día y no recompiló archivos. `build/` queda excluido de Git mediante la regla `/build/` de `.gitignore`.

## Recuperar una ruta de Git obsoleta

Si CMake falla al preparar SFML con `Git_VERSION=''`, comprueba qué ejecutable de Git encuentra PowerShell y vuelve a guardarlo en la caché de CMake:

    $gitMahou = (Get-Command git -CommandType Application).Source
    cmake -S . -B build "-DGIT_EXECUTABLE=$gitMahou" -DFETCHCONTENT_FULLY_DISCONNECTED=OFF
    cmake --build build --parallel 4

## Ejecución

Desde la raíz del proyecto:

    .\build\bin\Mahou.exe

El ejecutable está en `X:\Proyectos\Mahou\build\bin\Mahou.exe`. El estudiante confirmó que abre correctamente.

El juego carga `assets/fonts/Roboto.ttf` desde el directorio de trabajo. Al ejecutar desde el editor, configura la raíz del proyecto como directorio de trabajo.

Los archivos locales `historial.dat` y `configuracion.dat` se leen y guardan en el directorio de trabajo. [Persistencia y preferencias](diseno.md#10-preferencias-y-persistencia)

El juego reproduce en bucle `assets/audio/music/Musica.mp3` y usa `assets/audio/sfx/laserSmall_002.ogg` como efecto de disparo. Si falta alguno de estos recursos, su reproducción queda inactiva y Ajustes sigue disponible.

## Distribución para Windows

Desde la raíz del proyecto, compila la versión de distribución:

    cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
    cmake --build build-release --parallel 4 --target Mahou

Empaqueta `build-release/bin/Mahou.exe` junto con las DLL de MSYS2 UCRT64 que importa (`libgcc_s_seh-1.dll`, `libstdc++-6.dll` y `libwinpthread-1.dll`), los recursos de ejecución con sus rutas bajo `assets/` y los avisos de licencia. SFML está enlazada de forma estática.

Adjunta `Mahou-Windows-x64.zip` en **Releases** de GitHub y selecciona el commit del código utilizado para compilarlo. Para jugar, extrae todo el ZIP y abre `Mahou.exe` desde la carpeta extraída.
