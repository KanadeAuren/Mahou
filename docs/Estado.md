# Mahou — Estado del proyecto

## Comprobación del 20 de noviembre de 2026

En Windows 11 con PowerShell, CMake falló al regenerar la compilación porque la caché apuntaba a un ejecutable de Git que ya no existía. Se corrigió la ruta en la carpeta `build/` existente y se volvió a habilitar la descarga de dependencias. La configuración de CMake terminó correctamente y, desde otra sesión de PowerShell, Ninja confirmó que el ejecutable estaba al día. También se compiló y enlazó el código actual reutilizando las dependencias locales. El procedimiento está en [Configuracion.md](Configuracion.md).

## Comprobación del 19 de noviembre de 2026

Revisión en Windows 11, desde PowerShell en `X:\Proyectos\Mahou`. El código revisado corresponde al commit `a7087ba` de la rama `main`.

| Comprobación | Resultado |
| --- | --- |
| Código fuente | `src/main.cpp` configura una ventana de 1980 × 1080 titulada **Mahou**, dibuja un círculo rosa sobre fondo morado oscuro y atiende el evento de cierre. |
| Configuración | CMake generó correctamente los archivos de Ninja en modo `Debug` usando la carpeta `build/` existente. |
| Compilación | El comando terminó correctamente. Ninja encontró el ejecutable al día y no recompiló archivos. |
| Ejecución | El estudiante confirmó que `build/bin/Mahou.exe` abre correctamente. La comprobación en ejecución se limita a la apertura. |
| Git | El árbol de trabajo estaba limpio antes de esta actualización. La regla `/build/` de `.gitignore` excluye los archivos generados y Git no rastrea archivos en esa carpeta. |

Las versiones, rutas y comandos están en [Configuracion.md](configuracion.md).

## Alcance implementado

El prototipo se coordina desde `ejecutarJuego()`. Tiene movimiento, apuntado, disparo básico y enemigos de prueba que aparecen, persiguen al jugador, reciben daño e infligen daño por contacto. Quedan pendientes la cámara, las oleadas, los menús, la pausa, los resultados, las animaciones y las preferencias de audio.

## Módulos actuales

| Archivo | Responsabilidad |
| --- | --- |
| `ControlJuego.cpp` | Ventana, eventos y orden de actualización y dibujo. |
| `DatosPartida.h` | Estructuras compartidas del jugador, los blancos, los proyectiles y la partida. |
| `Entrada.cpp` | Dirección a partir de WASD y apuntado a partir del cursor. |
| `Entidades.cpp` | Movimiento y límites del jugador, persecución y generación de blancos. |
| `combate.cpp` | Creación y actualización de proyectiles, colisiones, daño y retirada de blancos derrotados. |
| `Presentacion.cpp` | Preparación de figuras y dibujo a partir del estado de la partida. |

El 20 de noviembre de 2026, `cmake --build build --parallel 4` regeneró la configuración, compiló los módulos con Ninja y enlazó `Mahou.exe` en Windows 11. Esta comprobación cubrió la compilación y el enlace.

## Implementado
- Ciclo principal trasladado a ejecutarJuego(), en ControlJuego.cpp.
- Declaración pública en ControlJuego.h.
- main.cpp llama a ejecutarJuego().
- ControlJuego.cpp incorporado al ejecutable mediante CMake.
- Movimiento preliminar con WASD. El círculo se desplaza a 1000 unidades por segundo, con dirección normalizada y límites provisionales.
- `Jugador` guarda posición, dirección de apuntado, radio y velocidad. `Partida` contiene al jugador y el tamaño de la escena.
- `obtenerApuntado()` convierte la posición del ratón a coordenadas del mundo y conserva la última dirección válida cuando el cursor coincide con el centro del jugador. Un círculo rojo dentro del jugador muestra esa dirección.

## Verificado
- Compilación satisfactoria.
- La ventana abre, conserva la escena de prueba y cierra correctamente.
- El 20 de noviembre de 2026 se recompiló `ControlJuego.cpp` y se enlazó `Mahou.exe` en Windows 11 con `cmake --build build --parallel 4`. La ejecución permitió observar el círculo en distintas posiciones durante la interacción con la ventana. La rapidez diagonal y los límites se revisaron en el código.

- El apuntado compiló y enlazó en Windows 11. En ejecución se observó el indicador rojo dentro del jugador, del lado del cursor. El caso del cursor sobre el centro se revisó en el código.

## Próximo paso

- Migrar el modelo y la lógica a tipos propios de C++. La revisión del código mostró que `DatosPartida.h`, Entidades y Combate todavía usan `sf::Vector2f`.
- Completar las oleadas y los resultados, e implementar el historial binario y sus dos consultas de menú. Los prototipos, algoritmos y pruebas de referencia se documentaron en [Diseno.md](diseno.md). Quedan pendientes de implementación y verificación.

## Disparo básico y duración

- El clic izquierdo lanza un proyectil que conserva la velocidad y la dirección del disparo. Al agotarse su tiempo de vida, se marca inactivo y se retira antes del dibujo.
- El proyectil viaja a 1800 unidades por segundo, dura 1,5 segundos y tiene un radio de colisión de 8 unidades. Si su hitbox toca o rebasa un borde de la escena, el proyectil se desactiva y se retira antes de dibujarlo.
- En Windows 11 se compiló y enlazó con CMake. Una prueba aislada comprobó el contacto con los cuatro bordes, la retirada de un proyectil que nace solapado con una pared y la expiración dentro de la escena. Queda pendiente la comprobación visual.
- Los blancos tienen radio 35 y vida inicial 90. Cada proyectil daña en 20 al primer blanco vivo de su trayectoria y se consume. El blanco sale de la simulación y del dibujo al llegar a cero.
- El jugador empieza con 100 de vida y cada contacto válido con un blanco le resta 20. Tras un golpe no letal, se pinta de verde durante 1 segundo de invulnerabilidad. La vida actual se muestra en la esquina superior izquierda y se limita a cero.
- Al llegar a cero de vida, `Partida::resultado` cambia de `EnCurso` a `Derrota`. Se detienen la simulación y los controles de juego. La escena sigue dibujándose con el mensaje «Derrota» y la ventana se puede cerrar.
- La versión con derrota compiló y enlazó en Windows 11. Una prueba aislada confirmó el estado inicial y que un golpe letal deja la vida en cero. La ventana de prueba dejó de estar disponible antes de que se pudiera verificar el mensaje en pantalla.
- El cambio compiló y enlazó en Windows 11. Una prueba aislada verificó el daño único ante contactos simultáneos, la expiración de la protección y la vida negativa. En ejecución se observó el contador con valores negativos. El color verde quedó pendiente de confirmar visualmente.
- En Windows 11 se compiló y enlazó el cambio. Una prueba aislada verificó el disparo que pasa de largo, el contacto entre fotogramas, la secuencia de vida 50 → 30 → 10 → 0 y que el blanco derrotado deja de consumir proyectiles. Queda pendiente comprobarlo en pantalla.
- La versión de cuatro blancos compiló y enlazó. Una prueba aislada verificó el contacto tangente con el jugador, la exclusión de blancos derrotados y que cada disparo daña al primer blanco vivo que cruza.
- Los blancos se almacenan en un `std::vector<Blanco>`. Al llegar a cero de vida, el blanco se destruye como elemento del vector y su espacio queda disponible para reutilizarse. La compilación y una prueba aislada confirmaron que se reduce el tamaño del vector y un segundo disparo del mismo fotograma puede alcanzar al blanco siguiente.
- La escena empieza vacía y cada 2 segundos intenta generar un blanco en una posición aleatoria. Su círculo debe quedar dentro de la escena y fuera de la zona de 350 unidades del jugador. Un turno con 30 intentos fallidos vuelve a esperar 2 segundos. La compilación y una prueba aislada verificaron los tiempos, el máximo de intentos y los límites de aparición.
- Un contorno rojo muestra la zona de generación alrededor del jugador. El máximo provisional es de 10 blancos simultáneos. Una prueba aislada verificó que se omiten las apariciones al llegar al máximo y se reanudan en el siguiente turno con espacio. El cambio compiló y enlazó.
- Los blancos persiguen al jugador a una rapidez provisional de 300 unidades por segundo. El movimiento usa `deltaTime` y se detiene si alcanzan su posición. La compilación y una prueba aislada verificaron la rapidez en diagonal, el cambio de dirección y el contacto sin rebasar al jugador. Queda pendiente comprobar la persecución en pantalla.
- En Windows 11 se compiló y enlazó con CMake. Una prueba aislada de la actualización comprobó el avance mientras el proyectil está activo y la retirada al vencer, al sobrepasar la duración o al estar ya inactivo. La desaparición en pantalla queda pendiente de comprobación visual.
