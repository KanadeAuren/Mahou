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

## Estado actual del Avance 1

- La partida arranca directamente desde `ejecutarJuego()`. El jugador se mueve con WASD dentro de la escena, apunta con el ratón y dispara un proyectil por cada clic izquierdo. Al perder el foco se detiene la simulación hasta recuperarlo.
- La partida activa cinco oleadas en los segundos 0, 15, 30, 40 y 50. La generación atiende las primeras apariciones pendientes cada 0,5 segundos, con hasta 30 intentos por turno y el límite actual de 2 enemigos simultáneos. Los enemigos persiguen al jugador y se retiran al agotar su vida.
- Los proyectiles causan 20 de daño al primer enemigo alcanzado y se retiran al impactar, tocar un borde o expirar a los 1,5 segundos. El jugador empieza con 100 puntos de vida. Cada golpe por contacto resta 20 y, si sobrevive, activa 1 segundo de invulnerabilidad.
- La interfaz muestra la vida, el tiempo de simulación, la última oleada iniciada y los enemigos derrotados. Al llegar a cero, la simulación se congela y aparece «DERROTA» sobre la escena. La ventana sigue atendiendo el cierre.

## Módulos actuales

| Archivo | Responsabilidad |
| --- | --- |
| `ControlJuego.cpp` | Ventana, eventos y orden de actualización y dibujo. |
| `Vector2.h` | Vectores de dos componentes `float` y operaciones básicas en C++ puro. |
| `DatosPartida.h` | Estructuras compartidas del jugador, los enemigos, los proyectiles y la partida. |
| `Entrada.cpp` | Dirección a partir de WASD y apuntado a partir del cursor. |
| `Entidades.cpp` | Movimiento y límites del jugador, persecución y generación de enemigos. |
| `Combate.cpp` | Creación y actualización de proyectiles, colisiones, daño y retirada de enemigos derrotados. |
| `Presentacion.cpp` | Preparación de figuras y dibujo a partir del estado de la partida. |

El 20 de noviembre de 2026, `cmake --build build --parallel 4` regeneró la configuración, compiló los módulos con Ninja y enlazó `Mahou.exe` en Windows 11. Esta comprobación cubrió la compilación y el enlace.

## Implementado
- Ciclo principal trasladado a ejecutarJuego(), en ControlJuego.cpp.
- Declaración pública en ControlJuego.h.
- main.cpp llama a ejecutarJuego().
- ControlJuego.cpp incorporado al ejecutable mediante CMake.
- Movimiento preliminar con WASD. El círculo se desplaza a 1000 unidades por segundo, con dirección normalizada y límites provisionales.
- `Jugador` guarda posición, dirección de apuntado, radio y velocidad. `Partida` contiene al jugador y el tamaño de la escena.
- Presentación convierte el píxel del cursor a coordenadas del mundo. `obtenerApuntado()` calcula la dirección y conserva la anterior cuando el cursor coincide con el centro del jugador. Un círculo rojo dentro del jugador muestra esa dirección.

## Verificado
- Compilación satisfactoria.
- La ventana abre, conserva la escena de prueba y cierra correctamente.
- El 20 de noviembre de 2026 se recompiló `ControlJuego.cpp` y se enlazó `Mahou.exe` en Windows 11 con `cmake --build build --parallel 4`. La ejecución permitió observar el círculo en distintas posiciones durante la interacción con la ventana. La rapidez diagonal y los límites se revisaron en el código.

- El apuntado compiló y enlazó en Windows 11. En ejecución se observó el indicador rojo dentro del jugador, del lado del cursor. El caso del cursor sobre el centro se revisó en el código.

## Próximo paso

- Ajustar los tiempos, las cantidades y los atributos tras probar las oleadas en partida. Quedan pendientes la victoria al derrotar al jefe y la pantalla de resultados con reinicio.
- Implementar los menús, la pausa con Esc y el módulo Historial para leer y guardar partidas terminadas en binario y calcular las mejores partidas y las estadísticas por jugador desde el menú principal. Los prototipos, algoritmos y pruebas de referencia están en [Diseno.md](Diseno.md).
- Quedan pendientes la cámara de seguimiento, las animaciones, la música, los efectos y la persistencia de las preferencias de audio.

## Corte para el Avance 1

El 23 de noviembre de 2026 se comprobó que la compilación de CMake y Ninja estaba al día. Se volvió a compilar y ejecutar, sin SFML, una prueba de operaciones vectoriales, movimiento, persecución, impacto y daño por contacto. La prueba compara el daño con la vida máxima configurada, que ahora es 200.

El prototipo permite demostrar movimiento, apuntado, disparo, generación y persecución de enemigos, daño, invulnerabilidad y derrota. El modelo, las entidades y el combate usan tipos propios de C++. El controlador todavía usa SFML para la ventana, los eventos y el reloj. En ese corte, la generación era periódica. Las oleadas programadas se incorporaron después. La victoria, el historial binario, las mejores partidas y las estadísticas siguen pendientes.

El diseño revisado incorpora las observaciones sobre el perfil. El archivo `Perfil_Academico.docx` conserva la versión enviada originalmente. [Diseño revisado](diseno.md) · [Observaciones del docente](OBSERVACIONES_Perfil_Ruiz.docx)

## Tipos de enemigo

`Enemigo::atributosPorTipo` contiene cinco filas de atributos. `crearEnemigo()` copia los valores del tipo elegido a cada instancia. En la prueba de este cambio, la generación todavía creaba solo básicos. Los atributos de los otros tipos son provisionales.

El 26 de noviembre de 2026 se compiló y enlazó el juego con CMake y Ninja en Windows. Una prueba aislada en C++17, sin SFML, verificó la generación del básico, el avance distinto del rápido y el uso de su radio y daño en la colisión con el jugador. Queda pendiente la comprobación visual.

Mientras se preparan los sprites, los enemigos se dibujan como círculos. Presentación asigna el color por tipo: cian al básico, naranja al rápido, azul al tanque, magenta al minijefe y rojo al jefe. La compilación con CMake y Ninja terminó correctamente. Una captura de la ventana confirmó el cian del básico, que era el único tipo programado en la primera prueba de color.

## Oleadas

El plan está en `Partida::planOleadas`. `actualizarOleadas()` avanza el reloj y activa filas una sola vez. `actualizarGeneracion()` recorre las cantidades pendientes y descuenta una aparición cuando logra colocar al enemigo.

El juego compiló y enlazó en Windows con CMake y Ninja. Una prueba aislada en C++17 comprobó la activación de las cinco oleadas, el orden de aparición, la conservación de pendientes con cupo lleno o sin posiciones válidas y la aparición única del minijefe y el jefe. Una captura en ejecución confirmó la aparición de enemigos básicos en la primera oleada. El recorrido completo en pantalla queda pendiente.

## Contadores de partida

`Partida` mantiene el reloj de simulación, la última oleada iniciada y el contador de enemigos derrotados. Combate suma una baja cuando retira a un enemigo cuya vida llegó a cero. Presentación lee los tres datos para dibujar los indicadores.

El juego compiló y enlazó con CMake y Ninja en Windows. Una prueba aislada verificó el arranque en cero, la activación de la segunda oleada a los 15 segundos y que un impacto letal incrementa el contador una sola vez. En pantalla se revisaron los indicadores al inicio de la primera oleada.

## Vectores del modelo

`Vector2.h` define un vector con componentes `float x` y `float y`. El producto escalar, las longitudes, la suma, la resta, el escalado y la división se expresan con funciones libres nombradas. El jugador, los enemigos, los proyectiles y la partida usan este tipo. Presentación convierte entre las coordenadas de SFML y las del modelo.

En Windows se compiló y enlazó el juego. Una prueba compilada con C++17 sin cabeceras ni bibliotecas de SFML comprobó las operaciones vectoriales, el movimiento, la persecución, el impacto de un proyectil y el daño por contacto. El apuntado y el dibujo se comprobaron mediante la compilación del juego.

La versión con funciones libres compiló y enlazó en Windows. Se ejecutaron una prueba aislada de producto escalar, longitudes y suma acumulada, y la prueba de oleadas y bajas del apartado anterior.

## Fuente de la interfaz

Presentación carga Roboto una vez al iniciar y la usa para el contador de vida y el mensaje de derrota. En Windows se compiló y enlazó el cambio. En ejecución se verificaron el contador en cero y «DERROTA» centrado sobre la escena.

## Disparo básico y duración

- El clic izquierdo lanza un proyectil que conserva la velocidad y la dirección del disparo. Al agotarse su tiempo de vida, se marca inactivo y se retira antes del dibujo.
- El proyectil viaja a 1800 unidades por segundo, dura 1,5 segundos y tiene un radio de colisión de 8 unidades. Si su hitbox toca o rebasa un borde de la escena, el proyectil se desactiva y se retira antes de dibujarlo.
- En Windows 11 se compiló y enlazó con CMake. Una prueba aislada comprobó el contacto con los cuatro bordes, la retirada de un proyectil que nace solapado con una pared y la expiración dentro de la escena. Queda pendiente la comprobación visual.
- Los enemigos tienen radio 35 y vida inicial 90. Cada proyectil daña en 20 al primer enemigo vivo de su trayectoria y se consume. El enemigo sale de la simulación y del dibujo al llegar a cero.
- El jugador empieza con 200 de vida y cada contacto válido con un enemigo le resta 20. Tras un golpe no letal, se pinta de verde durante 1 segundo de invulnerabilidad. La vida actual se muestra en la esquina superior izquierda y se limita a cero.
- Al llegar a cero de vida, `Partida::resultado` cambia de `EnCurso` a `Derrota`. Se detienen la simulación y los controles de juego. La escena sigue dibujándose con el mensaje «Derrota» y la ventana se puede cerrar.
- La versión con derrota compiló y enlazó en Windows 11. Una prueba aislada confirmó el estado inicial y que un golpe letal deja la vida en cero. En esa prueba quedó pendiente ver el mensaje. La comprobación visual posterior está registrada en «Fuente de la interfaz».
- El cambio compiló y enlazó en Windows 11. En una versión anterior, una prueba aislada verificó el daño único ante contactos simultáneos y la expiración de la protección. Esa versión mostraba valores negativos en el contador. La comprobación posterior registró el contador en cero al perder. El color verde quedó pendiente de confirmar visualmente.
- En Windows 11 se compiló y enlazó el cambio. Una prueba aislada verificó el disparo que pasa de largo, el contacto entre fotogramas, la secuencia de vida 50 → 30 → 10 → 0 y que el enemigo derrotado deja de consumir proyectiles. Queda pendiente comprobarlo en pantalla.
- La versión de cuatro enemigos compiló y enlazó. Una prueba aislada verificó el contacto tangente con el jugador, la exclusión de enemigos derrotados y que cada disparo daña al primer enemigo vivo que cruza.
- Los enemigos se almacenan en un `std::vector<Enemigo>`. Al llegar a cero de vida, el enemigo se destruye como elemento del vector y su espacio queda disponible para reutilizarse. La compilación y una prueba aislada confirmaron que se reduce el tamaño del vector y un segundo disparo del mismo fotograma puede alcanzar al enemigo siguiente.
- La escena empieza vacía y cada 2 segundos intenta generar un enemigo en una posición aleatoria. Su círculo debe quedar dentro de la escena y fuera de la zona de 350 unidades del jugador. Un turno con 30 intentos fallidos vuelve a esperar 2 segundos. La compilación y una prueba aislada verificaron los tiempos, el máximo de intentos y los límites de aparición.
- Un contorno rojo muestra la zona de generación alrededor del jugador. El máximo provisional es de 10 enemigos simultáneos. Una prueba aislada verificó que se omiten las apariciones al llegar al máximo y se reanudan en el siguiente turno con espacio. El cambio compiló y enlazó.
- Los enemigos persiguen al jugador a una rapidez provisional de 300 unidades por segundo. El movimiento usa `deltaTime` y se detiene si alcanzan su posición. La compilación y una prueba aislada verificaron la rapidez en diagonal, el cambio de dirección y el contacto sin rebasar al jugador. Queda pendiente comprobar la persecución en pantalla.
- En Windows 11 se compiló y enlazó con CMake. Una prueba aislada de la actualización comprobó el avance mientras el proyectil está activo y la retirada al vencer, al sobrepasar la duración o al estar ya inactivo. La desaparición en pantalla queda pendiente de comprobación visual.
- El tipo del prototipo se renombró a `Enemigo` en el modelo, el combate y la presentación. El proyecto se compiló y enlazó con CMake y Ninja en Windows.
