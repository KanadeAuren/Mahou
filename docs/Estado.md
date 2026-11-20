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

El prototipo se coordina desde `ejecutarJuego()`. Quedan pendientes la separación en módulos de la lógica de juego, la cámara, los disparos, los enemigos, las oleadas, el combate, los menús, la pausa, los resultados, las animaciones y las preferencias de audio.

## Implementado
- Ciclo principal trasladado a ejecutarJuego(), en ControlJuego.cpp.
- Declaración pública en ControlJuego.h.
- main.cpp llama a ejecutarJuego().
- ControlJuego.cpp incorporado al ejecutable mediante CMake.
- Movimiento preliminar con WASD en `ControlJuego.cpp`. El círculo se desplaza a 1000 unidades por segundo, con dirección normalizada y límites provisionales.
- `Jugador` guarda posición, dirección de apuntado, radio y velocidad. `Partida` contiene al jugador y el tamaño de la escena.
- `obtenerApuntado()` convierte la posición del ratón a coordenadas del mundo y conserva la última dirección válida cuando el cursor coincide con el centro del jugador. Un círculo rojo dentro del jugador muestra esa dirección.

## Verificado
- Compilación satisfactoria.
- La ventana abre, conserva la escena de prueba y cierra correctamente.
- El 20 de noviembre de 2026 se recompiló `ControlJuego.cpp` y se enlazó `Mahou.exe` en Windows 11 con `cmake --build build --parallel 4`. La ejecución permitió observar el círculo en distintas posiciones durante la interacción con la ventana. La rapidez diagonal y los límites se revisaron en el código.

- El apuntado compiló y enlazó en Windows 11. En ejecución se observó el indicador rojo dentro del jugador, del lado del cursor. El caso del cursor sobre el centro se revisó en el código.

## Próximo paso
- Continuar con el comportamiento de los enemigos.

## Disparo básico y duración

- El clic izquierdo lanza un proyectil que conserva la velocidad y la dirección del disparo. Al agotarse su tiempo de vida, se marca inactivo y se retira antes del dibujo.
- El proyectil viaja a 1800 unidades por segundo, dura 1,5 segundos y tiene un radio de colisión de 8 unidades. Si su hitbox toca o rebasa un borde de la escena, el proyectil se desactiva y se retira antes de dibujarlo.
- En Windows 11 se compiló y enlazó con CMake. Una prueba aislada comprobó el contacto con los cuatro bordes, la retirada de un proyectil que nace solapado con una pared y la expiración dentro de la escena. Queda pendiente la comprobación visual.
- Un blanco fijo de radio 35 y vida inicial 50 recibe 20 de daño por impacto. El proyectil se consume al tocarlo y el blanco sale de la simulación y del dibujo al llegar a cero.
- En Windows 11 se compiló y enlazó el cambio. Una prueba aislada verificó el disparo que pasa de largo, el contacto entre fotogramas, la secuencia de vida 50 → 30 → 10 → 0 y que el blanco derrotado deja de consumir proyectiles. Queda pendiente comprobarlo en pantalla.
- En Windows 11 se compiló y enlazó con CMake. Una prueba aislada de la actualización comprobó el avance mientras el proyectil está activo y la retirada al vencer, al sobrepasar la duración o al estar ya inactivo. La desaparición en pantalla queda pendiente de comprobación visual.
