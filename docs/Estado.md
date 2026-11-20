# Mahou — Estado del proyecto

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

El prototipo se concentra en `main()`. Quedan pendientes `ejecutarJuego()` y la separación en módulos, así como el movimiento, el apuntado, la cámara, los disparos, los enemigos, las oleadas, el combate, los menús, la pausa, los resultados, las animaciones y las preferencias de audio.

## Próximo paso

Preparar el ciclo de juego según el [diseño académico](diseno.md), empezando por delegar la coordinación a `ejecutarJuego()`. La verificación de una compilación desde cero queda pendiente.
