# Mahou — Estado del proyecto

## Situación actual

Se compiló Mahou en modo `Release` para Windows x64 y se preparó `build-release/Mahou-Windows-x64.zip` con el ejecutable, las DLL y los recursos que carga el juego. En Windows se verificó la integridad de la extracción y se detectó la ventana «Mahou» al iniciar el ejecutable extraído con MSYS2 fuera de `PATH`. La prueba automatizada terminó el proceso tras no confirmar el cierre normal. Quedan pendientes la comprobación manual del cierre y el audio, y una prueba en otra PC.

El **Avance 1 está completado**. Su [corte técnico](#corte-para-el-avance-1) documenta el prototipo de movimiento, apuntado, disparo y combate. La versión actual incluye también oleadas programadas, minijefe y jefe final, pausa, resultados, historial y audio con volúmenes configurables. Las entidades todavía se muestran con figuras provisionales.

En el código actual, el jugador se mueve a 500 unidades por segundo y el enemigo rápido a 850. El cupo es de 4 enemigos simultáneos. La primera oleada programa 9 rápidos, 3 tanques, 2 rápidos, 3 tanques y 5 rápidos, en ese orden. Las cinco oleadas se activan a los 0, 10, 30, 40 y 70 segundos de simulación. El contorno de la zona de generación tiene grosor cero.

En Windows, `cmake --build build --parallel 4` terminó correctamente y Ninja informó que la compilación estaba al día. Los parámetros recientes de balance y presentación se revisaron en el código.

## Sonido de disparo del 14 de diciembre de 2026

El disparo usa `assets/audio/sfx/laserSmall_002.ogg`. En Windows, Ninja confirmó que la compilación estaba al día. Una prueba con el módulo de audio de SFML cargó el efecto de 344 ms, comprobó que inició la reproducción y verificó que poner Efectos en 0 conserva el volumen de Música. El código de Control llama al efecto al crear el proyectil. Queda pendiente escuchar la mezcla durante una partida.

La entrega conserva un proyectil por clic izquierdo, sin intervalo adicional. [Decisión D-013](Decisiones.md#d-013--conservar-un-disparo-por-clic-para-la-entrega)

## Prueba de música del 13 de diciembre de 2026

Se conectó `assets/audio/music/Musica.mp3` como pista de fondo. En Windows, CMake y Ninja compilaron y enlazaron el juego. Una prueba con el módulo de audio y SFML confirmó que el MP3 abre, que su posición de reproducción avanza, que el bucle está habilitado y que se aplica el volumen seleccionado. Queda pendiente valorar cómo suena la pista durante una partida.

## Ajustes de audio del 11 de diciembre de 2026

Ajustes ofrece dos barras de 0 a 100 desde el menú principal y desde Pausa. Cada clic actualiza el volumen y escribe ambos valores en `configuracion.dat`. Al abrir el juego, cada dato ausente o inválido toma el valor 70. Las rutas provisionales de música y disparo están documentadas en la [guía de configuración](configuracion.md).

En Windows, CMake y Ninja compilaron y enlazaron el ejecutable, y la ventana abrió sin los archivos de audio. Una prueba aislada de C++ verificó el archivo ausente, el reemplazo al guardar de nuevo, los límites 0 y 100, y la recuperación parcial ante valores inválidos o truncados. Una prueba con SFML verificó las zonas de clic y permitió revisar visualmente las barras y el botón de regreso a Pausa. Quedan pendientes la navegación completa con clics en el ejecutable y la comprobación auditiva con los recursos definitivos.

## Revisión del 10 de diciembre de 2026

Se contrastaron el perfil corregido aprobado y el código del Avance 1 en Windows con PowerShell. Esta revisión fue documental y de código fuente. [Perfil aprobado](Perfil_Academico_Corregido.docx)

| Requisito o diferencia | Estado observado |
| --- | --- |
| Preferencias de volumen | Ajustes abre desde el menú y la pausa. El panel muestra el título y Volver. `Configuracion` declara 70 para música y efectos. Faltan los controles, la lectura, la validación, el guardado y la aplicación a la reproducción. |
| Intervalo de disparo | El clic izquierdo crea un proyectil en partida activa. En ese corte, el código aún difería del intervalo previsto en el perfil. La decisión de entrega quedó registrada el 14 de diciembre. |
| Balance provisional | En la primera oleada, el Anexo A indica 4 básicos, 3 tanques y 2 rápidos. El código agrega después 3 tanques y 5 rápidos. El minijefe tiene 40 puntos de vida en el código y 300 en el Anexo A. |
| Menú principal | El código ofrece las cinco acciones del requerimiento funcional 1, incluidas las dos consultas. Queda por resolver el mínimo de seis indicado en el criterio de aprobación. |

## Comprobación del 20 de noviembre de 2026

En Windows 11 con PowerShell, CMake falló al regenerar la compilación porque la caché apuntaba a un ejecutable de Git que ya no existía. Se corrigió la ruta en la carpeta `build/` existente y se volvió a habilitar la descarga de dependencias. La configuración de CMake terminó correctamente y, desde otra sesión de PowerShell, Ninja confirmó que el ejecutable estaba al día. También se compiló y enlazó el código actual reutilizando las dependencias locales. El procedimiento está en [Configuracion.md](configuracion.md).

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

## Comprobaciones anteriores de juego y navegación

Este apartado registra una versión anterior a los controles de volumen y a los últimos ajustes de balance.

- El juego abre el menú principal. Iniciar partida reinicia la sesión. Ajustes muestra su título y un botón para volver. Mejores partidas lista el historial por tiempo y Estadísticas por jugador consulta un nombre. El jugador se mueve con WASD dentro de la escena, apunta con el ratón y dispara un proyectil por cada clic izquierdo. Al perder el foco se detiene la simulación hasta recuperarlo. Esc alterna la pausa. El panel permite reanudar, abrir Configuración, reiniciar o salir al menú.
- En esa versión, la partida activaba cinco oleadas en los segundos 0, 10, 30, 40 y 50. La generación atendía las apariciones pendientes cada 0,5 segundos, con hasta 30 intentos por turno y un cupo de 10 enemigos simultáneos.
- Los proyectiles causan 20 de daño al primer enemigo alcanzado y se retiran al impactar, tocar un borde o expirar a los 1,5 segundos. El jugador empieza con 100 puntos de vida. Un golpe por contacto del enemigo básico resta 20 y, si sobrevive, activa 1 segundo de invulnerabilidad.
- La interfaz muestra la vida, el tiempo de simulación, la última oleada iniciada y los enemigos derrotados. La simulación se congela al llegar a cero de vida o derrotar al jefe. Sobre la escena aparece «DERROTA» o «VICTORIA», con el formulario de registro y un botón para volver al menú. La ventana sigue atendiendo el cierre.

El menú compiló y enlazó con CMake y Ninja. En ejecución se abrieron los tres paneles, se regresó al menú desde cada uno y se inició una partida con el reloj y las bajas en cero. El regreso desde Resultados quedó pendiente de verificación en ejecución.

La pausa compiló y enlazó. En ejecución se observó el panel, la alternancia con Esc, el reinicio con vida completa y tiempo en cero, y el regreso al menú principal. La automatización perdió el foco durante las pruebas de Configuración y reanudación por botón, que quedan pendientes de comprobar visualmente.

El botón Salir del juego del menú principal cierra la ventana y termina el proceso. Al salir de `ejecutarJuego()`, C++ libera los recursos locales. El juego compiló y una prueba en Windows confirmó que el botón cerró el proceso con código 0.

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
| `Historial.cpp` | Lectura y escritura de registros binarios, orden estable por tiempo y estadísticas por jugador. |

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

## Verificaciones para la defensa

- Comprobar el recorrido completo del panel Ajustes desde el menú y desde la pausa, incluido el guardado y la reapertura del juego. [Diseño de las preferencias](diseno.md#preferencias-de-audio)
- Completar una partida con el balance actual para comprobar la aparición del jefe, la victoria y el registro desde Resultados.
- Escuchar la música y el disparo durante una partida y confirmar que responden a los volúmenes guardados.

## Corte para el Avance 1

El 23 de noviembre de 2026 se comprobó que la compilación de CMake y Ninja estaba al día. Se volvió a compilar y ejecutar, sin SFML, una prueba de operaciones vectoriales, movimiento, persecución, impacto y daño por contacto. En ese corte, la vida máxima configurada era 200.

El prototipo permite demostrar movimiento, apuntado, disparo, generación y persecución de enemigos, daño, invulnerabilidad y derrota. El modelo, las entidades y el combate usan tipos propios de C++. El controlador todavía usa SFML para la ventana, los eventos y el reloj. En ese corte, la generación era periódica. Las oleadas programadas se incorporaron después. La victoria se incorporó después. El guardado binario se incorporó después. Las consultas del historial se incorporaron después.

El corte del Avance 1 se conserva como antecedente. El diseño vigente se basa en la versión corregida aprobada. [Perfil original](Perfil_Academico.docx) · [Perfil corregido](Perfil_Academico_Corregido.docx)

## Tipos de enemigo

`Enemigo::atributosPorTipo` contiene cinco filas de atributos. `crearEnemigo()` copia los valores del tipo elegido a cada instancia. En la prueba de este cambio, la generación todavía creaba solo básicos. Los atributos de los otros tipos son provisionales.

El 26 de noviembre de 2026 se compiló y enlazó el juego con CMake y Ninja en Windows. Una prueba aislada en C++17, sin SFML, verificó la generación del básico, el avance distinto del rápido y el uso de su radio y daño en la colisión con el jugador. Queda pendiente la comprobación visual.

Mientras se preparan los sprites, los enemigos se dibujan como círculos. Presentación asigna el color por tipo: cian al básico, naranja al rápido, azul al tanque, magenta al minijefe y rojo al jefe. La compilación con CMake y Ninja terminó correctamente. Una captura de la ventana confirmó el cian del básico, que era el único tipo programado en la primera prueba de color.

## Oleadas

El plan está en `Partida::planOleadas`. `actualizarOleadas()` avanza el reloj y activa filas una sola vez. `actualizarGeneracion()` recorre los grupos pendientes de izquierda a derecha y descuenta una aparición cuando logra colocar al enemigo. Cada fila admite hasta seis grupos y puede repetir tipos. La primera oleada programa 4 básicos, 3 tanques, 2 rápidos, 3 tanques y 5 rápidos, en ese orden. Cada enemigo debe quedar completamente fuera del círculo de 600 unidades de radio alrededor del jugador. Su centro puede quedar a un máximo de 2400 unidades del jugador.

El juego compiló y enlazó en Windows con CMake y Ninja. Una prueba aislada en C++17 comprobó la activación de las cinco oleadas, el orden de aparición, la conservación de pendientes con cupo lleno o sin posiciones válidas y la aparición única del minijefe y el jefe. Una captura en ejecución confirmó la aparición de enemigos básicos en la primera oleada. El recorrido completo en pantalla queda pendiente.

El cambio a grupos ordenados compiló y enlazó. Una prueba aislada verificó la secuencia tanque, rápido, tanque; la prioridad de la primera oleada y los reintentos cuando se llena el cupo o no hay posición válida.

La compilación y una prueba aislada comprobaron el límite de aparición. La prueba verificó 300 apariciones de básicos y jefes desde el centro y dos esquinas, y que el grupo queda pendiente si el enemigo no cabe en el mapa.

## Mapa y cámara

El mapa provisional mide 26 400 × 14 000 unidades (`Partida::tamanoEscenario`). La cámara aplica un factor de zoom de 1,8 y muestra 3564 × 1944 unidades. El jugador empieza en el centro. Presentación limita la cámara a los bordes del mapa, dibuja un contorno interior y usa la vista de la ventana para los indicadores y el mensaje de derrota. El cursor se convierte mediante la vista del mundo.

Ninja confirmó que la compilación actual estaba al día. En una comprobación visual anterior, una captura confirmó el dibujo de los indicadores y un disparo desde la posición inicial. El desplazamiento hasta la esquina y el apuntado con la cámara desplazada quedan pendientes de comprobación visual.

## Victoria

Combate devuelve a Control una señal al retirar al jefe. Control fija `Victoria` antes del daño por contacto. La escena y los indicadores quedan congelados y Presentación muestra el resultado.

El juego compiló y enlazó. Una prueba aislada verificó las bajas del minijefe y del jefe y que solo el golpe letal al jefe activa la señal de victoria. Una escena de prueba mostró «VICTORIA» con los indicadores finales. Queda pendiente comprobar el final durante una partida completa.

## Registro binario

Tras ganar o perder, el juego pide un nombre de hasta 31 caracteres ASCII imprimibles. Enter confirma e intenta añadir un registro a `historial.dat` en el directorio de trabajo. La pantalla indica si se guardó. El registro contiene nombre, resultado, tiempo, oleada y enemigos derrotados. Mejores partidas lee el archivo, ordena por tiempo mediante inserción estable y muestra siete partidas por página. Estadísticas solicita el nombre exacto y muestra la cantidad de partidas, el porcentaje de victorias y el tiempo promedio. Una prueba aislada pasó los casos de empate, estadísticas, archivo ausente y registro truncado. En Windows se verificaron los dos paneles con un archivo de ocho partidas, incluida la segunda página y una consulta de 2 partidas, 50 % de victorias y 70 segundos de promedio.

El juego compiló y enlazó. Una prueba aislada reabrió el archivo en binario y comprobó que dos registros se anexan y que sus campos se conservan. En una ejecución del juego se confirmó que la interfaz de derrota produjo un único registro binario válido en una carpeta de prueba. La captura del nombre previsto por la automatización quedó sin confirmar.

## Contadores de partida

`Partida` mantiene el reloj de simulación, la última oleada iniciada y el contador de enemigos derrotados. Combate suma una baja cuando retira a un enemigo cuya vida llegó a cero. Presentación lee los tres datos para dibujar los indicadores.

El juego compiló y enlazó con CMake y Ninja en Windows. Una prueba aislada verificó el arranque en cero, la activación de la segunda oleada a los 15 segundos en el plan de entonces y que un impacto letal incrementa el contador una sola vez. En pantalla se revisaron los indicadores al inicio de la primera oleada.

## Vectores del modelo

`Vector2.h` define un vector con componentes `float x` y `float y`. El producto escalar, las longitudes, la suma, la resta, el escalado y la división se expresan con funciones libres nombradas. El jugador, los enemigos, los proyectiles y la partida usan este tipo. Presentación convierte entre las coordenadas de SFML y las del modelo.

En Windows se compiló y enlazó el juego. Una prueba compilada con C++17 sin cabeceras ni bibliotecas de SFML comprobó las operaciones vectoriales, el movimiento, la persecución, el impacto de un proyectil y el daño por contacto. El apuntado y el dibujo se comprobaron mediante la compilación del juego.

La versión con funciones libres compiló y enlazó en Windows. Se ejecutaron una prueba aislada de producto escalar, longitudes y suma acumulada, y la prueba de oleadas y bajas del apartado anterior.

## Fuente de la interfaz

Presentación carga Roboto una vez al iniciar y la usa para el contador de vida y el mensaje de derrota. En Windows se compiló y enlazó el cambio. En ejecución se verificaron el contador en cero y «DERROTA» centrado sobre la escena.

## Disparo básico y duración

- La colisión por contacto se comprueba en `colisionanCirculos()`. El juego compiló y una prueba aislada verificó círculos separados, superpuestos y tangentes, además del daño tras expirar la invulnerabilidad.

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
- Antes de incorporar las oleadas, la escena empezaba vacía y cada 2 segundos intentaba generar un enemigo en una posición aleatoria. Su círculo debe quedar dentro de la escena y fuera de la zona de 350 unidades del jugador. Un turno con 30 intentos fallidos vuelve a esperar 2 segundos. La compilación y una prueba aislada verificaron los tiempos, el máximo de intentos y los límites de aparición.
- Un contorno rojo muestra la zona de generación alrededor del jugador. El máximo provisional es de 10 enemigos simultáneos. Una prueba aislada verificó que se omiten las apariciones al llegar al máximo y se reanudan en el siguiente turno con espacio. El cambio compiló y enlazó.
- Los enemigos persiguen al jugador a una rapidez provisional de 300 unidades por segundo. El movimiento usa `deltaTime` y se detiene si alcanzan su posición. La compilación y una prueba aislada verificaron la rapidez en diagonal, el cambio de dirección y el contacto sin rebasar al jugador. Queda pendiente comprobar la persecución en pantalla.
- En Windows 11 se compiló y enlazó con CMake. Una prueba aislada de la actualización comprobó el avance mientras el proyectil está activo y la retirada al vencer, al sobrepasar la duración o al estar ya inactivo. La desaparición en pantalla queda pendiente de comprobación visual.
- El tipo del prototipo se renombró a `Enemigo` en el modelo, el combate y la presentación. El proyecto se compiló y enlazó con CMake y Ninja en Windows.
