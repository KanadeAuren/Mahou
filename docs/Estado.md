# Mahou — Estado del proyecto

## Comprobación del 20 de noviembre de 2026

En Windows 11 con PowerShell, CMake falló al regenerar la compilación porque la caché apuntaba a un ejecutable de Git que ya no existía. Se corrigió la ruta en la carpeta `build/` existente y se volvió a habilitar la descarga de dependencias. La configuración de CMake terminó correctamente y, desde otra sesión de PowerShell, Ninja confirmó que el ejecutable estaba al día. También se compiló y enlazó el código actual reutilizando las dependencias locales. El procedimiento está en [Configuracion.md](Configuracion.md).

## Comprobación del 19 de noviembre de 2026

Revisión en Windows 11, desde PowerShell en `X:\Proyectos\Mahou`. El código revisado corresponde al commit `a7087ba` de la rama `main`.

| Comprobación | Resultado |
| --- | --- |
| Código fuente | `src/main.cpp` configura una ventana de 1280 × 720 titulada **Mahou**, dibuja un círculo rosa sobre fondo morado oscuro y atiende el evento de cierre. |
| Configuración | CMake generó correctamente los archivos de Ninja en modo `Debug` usando la carpeta `build/` existente. |
| Compilación | El comando terminó correctamente. Ninja encontró el ejecutable al día y no recompiló archivos. |
| Ejecución | El estudiante confirmó que `build/bin/Mahou.exe` abre correctamente. La comprobación en ejecución se limita a la apertura. |
| Git | El árbol de trabajo estaba limpio antes de esta actualización. La regla `/build/` de `.gitignore` excluye los archivos generados y Git no rastrea archivos en esa carpeta. |

Las versiones, rutas y comandos están en [Configuracion.md](configuracion.md).

## Alcance implementado

El prototipo se concentra en `main()`. Quedan pendientes la separación en módulos, así como el movimiento, el apuntado, la cámara, los disparos, los enemigos, las oleadas, el combate, los menús, la pausa, los resultados, las animaciones y las preferencias de audio.

## Implementado
- Ciclo principal trasladado a ejecutarJuego(), en ControlJuego.cpp.
- Declaración pública en ControlJuego.h.
- main.cpp llama a ejecutarJuego().
- ControlJuego.cpp incorporado al ejecutable mediante CMake.

## Verificado
- Compilación satisfactoria.
- La ventana abre, conserva la escena de prueba y cierra correctamente.

## Siguiente tarea
- Incorporar movimiento del jugador.