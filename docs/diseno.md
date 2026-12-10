# Mahou — Diseño de la versión académica

Este documento describe la versión académica de Mahou tras la revisión del perfil. Recoge las correcciones solicitadas para la entrega conjunta del perfil corregido y el Avance 1. [Observaciones del perfil](OBSERVACIONES_Perfil_Ruiz.docx)

Fuera de esta versión: selección de clases, ataques cargados, habilidades especiales, experiencia, subidas de nivel, dinero, cofres, compras, pasivos y amuletos.

Mahou — Diseño de la versión académica
Fecha de redacción: 19 de noviembre de 2026.

## 1. Propósito y alcance vigente

El perfil académico originalmente enviado se conserva como referencia. Las observaciones de la revisión 1 se incorporan en este diseño. [Perfil original](Perfil_Academico.docx)

El contenido describe el comportamiento previsto, no el estado de implementación. El funcionamiento comprobado, los errores y la siguiente tarea se registrarán en Estado.md; el entorno y los comandos de compilación y ejecución corresponden a Configuracion.md.

Las ampliaciones se documentarán por separado en Diseno_Ampliado.md. No deben incorporarse a una tarea de implementación salvo que esta las incluya expresamente. El perfil ampliado y los documentos históricos no sustituyen este alcance.

## Incluido

- Un jugador, una hechicera controlable y un mapa con límites.
- Movimiento mediante teclado y apuntado mediante ratón.
- Ataque mágico básico con proyectiles e intervalo entre disparos.
- Enemigos básicos, rápidos, tanques, minijefes y un jefe final.
- Apariciones progresivas, persecución, colisiones y daño.
- Invulnerabilidad temporal del personaje después de recibir daño.
- Menú principal, ajustes de audio, indicadores de partida, pausa y resultados.
- Animaciones, música y efectos de sonido.
- Lectura, validación y almacenamiento local de las preferencias de volumen.
- Registro binario de partidas finalizadas y consultas de mejores partidas y estadísticas desde el menú.

## Excluido:
Selección de clases, Aventurera, ataques cargados, habilidades especiales, experiencia, subidas de nivel, puntos de mejora, dinero, cofres, compras, inventario, pasivos y amuletos. También quedan fuera la reanudación de sesiones, el multijugador, los servicios en línea y las bases de datos.

No se añadirán estructuras o campos para estas funciones excluidas únicamente para anticipar su posible implementación futura.

## 2. Concepto del juego

### Identificación del problema

Mahou debe representar el estado de una sesión y actualizarlo a partir de las acciones del jugador y el tiempo de simulación. El programa debe determinar cuándo dos entidades entran en contacto, aplicar daño según las reglas de combate y aumentar la dificultad mediante una secuencia de oleadas. Al finalizar una sesión, debe conservar el desempeño obtenido para que el jugador pueda consultar y comparar partidas entre ejecuciones.

El menú principal ofrece **Jugar**, **Mejores partidas**, **Estadísticas**, **Ajustes de música**, **Ajustes de efectos** y **Salir**. Al iniciar una sesión se solicita el nombre del jugador. Las mejores partidas se ordenan por tiempo de supervivencia y las estadísticas se calculan para el nombre consultado.
Mahou es un videojuego individual de acción y supervivencia en dos dimensiones, con vista superior y ambientación fantástica. El jugador controla una hechicera que se desplaza por un mapa, apunta con el cursor y dispara contra enemigos que la persiguen.

El objetivo es mantenerse con vida hasta enfrentar y derrotar al jefe final. La partida termina con victoria al derrotarlo o con derrota cuando la vida de la hechicera llega a cero. Eliminar enemigos comunes o minijefes no otorga experiencia, dinero ni objetos en esta versión.

Se busca un combate legible, controles que respondan de manera consistente y una presentación cuidada. La dificultad se ajustará mediante las características de los enemigos y su programación de apariciones.


## 3. Controles y entrada
| Acción | Entrada | Comportamiento |
| --- | --- | --- |
| Movimiento | W, A, S y D | Desplazamiento por el mapa; puede realizarse mientras se dispara. |
| Apuntado | Posición del cursor | Dirección desde la hechicera hacia el cursor en coordenadas del mundo. |
| Ataque básico | Botón izquierdo del ratón | Solicita un disparo sujeto al intervalo entre ataques, el proyectil se dispara en la direccion hacia la posicion del mouse al momento de disparse, y sigue hasta chocar con un enemigo o superar un tiempo que se declare. La modalidad de pulsación o mantenimiento está pendiente de decisión. |
| Pausa y reanudación | Esc durante la partida | Alterna la pausa mientras la sesión siga en curso. |
| Interfaz | Ratón | Permite activar botones y modificar los controles de volumen. |

La entrada de ataque solo se procesa cuando la partida está en curso y sin pausa. Interactuar con un menú no debe producir disparos ni movimiento de enemigos o el jugador. Al reiniciar se descartan solicitudes de entrada de la sesión anterior.

## 4. Desarrollo de una partida

1. El programa carga la configuración y los recursos necesarios y muestra el menú principal.
2. Al iniciar, prepara una nueva Partida: vida completa, posición inicial válida, colecciones vacías, tiempo en cero y controles de generación reiniciados.
3. Durante la sesión se procesan el movimiento, el apuntado, los disparos, la generación de enemigos y el combate.
4. Los enemigos aparecen según una programación temporal. Los minijefes y el jefe final tienen controles que evitan repetir una aparición ya realizada.
5. La pausa detiene la simulación hasta que se reanude.
6. Al cumplirse una condición de finalización, se detiene la simulación y se muestran los resultados.
7. Desde resultados se puede reiniciar o volver al menú. Reiniciar crea una sesión nueva y conserva los recursos cargados y las preferencias de audio.

## 5. Reglas de movimiento y combate

## 5.1. Tiempo y desplazamiento
El movimiento utiliza el tiempo transcurrido entre fotogramas (`deltaTime`), expresado en segundos:

`desplazamiento = direccionMovimiento * velocidad * deltaTime`

La dirección de movimiento se normaliza cuando es distinta de cero para evitar que las diagonales sean más rápidas. Si no hay entrada de movimiento, la posición no cambia por este sistema.

Los límites deben mantener dentro del mapa el área de colisión de la hechicera, considerando su radio. `Partida::tamanoEscenario` guarda las dimensiones del mapa. El mapa provisional mide 26 400 × 14 000 unidades. El jugador comienza en su centro y su radio se tiene en cuenta para limitar el movimiento.

## 5.2. Apuntado y disparos
La posición del cursor se convierte de coordenadas de ventana a coordenadas del mundo mediante la vista de la partida. La dirección de apuntado se obtiene de la diferencia entre esa posición y la posición de la hechicera.

Si esa diferencia es cero, no se normaliza: se conserva la última dirección válida. Al iniciar una partida deberá establecerse una dirección válida predeterminada.

Cuando existe una solicitud de ataque y `tiempoEnfriamiento` ha llegado a cero, se crea un proyectil y se reinicia el temporizador con `intervaloAtaque`. Mientras el temporizador sea positivo no se permite otro disparo. Su reducción depende de `deltaTime` y se limita a un mínimo de cero.

Cada proyectil almacena su posición, velocidad, daño, duración restante, radio de colisión y estado de actividad. Se desplaza según su velocidad y `deltaTime`, y se desactiva al agotar su duración o impactar contra un enemigo. Un proyectil básico causa daño a un solo enemigo y se consume al impactar.

La velocidad, duración y punto de aparición de los proyectiles son parámetros pendientes de balance. No existe carga de ataques ni acción especial con el botón derecho.

## 5.3. Colisiones y daño
Las colisiones de combate se aproximan mediante círculos. Dos entidades están en contacto cuando:

`distanciaCuadrada(posA, posB) <= (radioA + radioB) * (radioA + radioB)`

Esta comprobación permite evitar el cálculo de una raíz cuadrada. Solo se procesan entidades activas.

Como regla inicial de implementación, el daño recibido se calcula mediante:

`danoNeto = max(0, danoBase - defensaObjetivo)`

Los enemigos del modelo académico no tienen defensa, por lo que reciben el daño del proyectil sin reducción. Para el jugador se utiliza su campo `defensa`. La salud se limita a un mínimo de cero.

La fórmula anterior concreta la reducción por defensa para esta primera versión y puede revisarse expresamente durante el balance. No hay golpes críticos, estados alterados, empuje ni daño entre enemigos en esta primera version.

Cuando un enemigo llega a cero de vida, se desactiva y deja de moverse o causar daño. Si es el jefe final, se registra la condición de victoria. Las entidades inactivas se eliminan de las colecciones en una fase segura, sin invalidar los recorridos que resuelven impactos.

## 5.4. Contacto e invulnerabilidad
Un enemigo activo puede dañar a la hechicera por contacto cuando su temporizador de invulnerabilidad está en cero. Después de aplicar el daño se activa un período de invulnerabilidad que impide recibir nuevos golpes, incluso de otros enemigos.

El temporizador disminuye con `deltaTime` hasta cero. La invulnerabilidad dura 1 segundo y el cuerpo del jugador se dibuja en verde durante ese tiempo. La vida actual aparece en la esquina superior izquierda.

En el prototipo, el jugador empieza con 100 puntos de vida y cada enemigo básico inflige 20 por contacto. La vida se limita a un mínimo de cero.

## 5.5. Finalización

La victoria corresponde a la derrota del jefe final; la derrota, a la vida del jugador igual a cero. Una vez fijado el resultado, no se siguen actualizando el combate ni el tiempo de la sesión.

El prototipo inicia en `EnCurso`. Al terminar, la ventana conserva la escena y los indicadores finales y muestra «VICTORIA» o «DERROTA». Sigue atendiendo el evento de cierre.

Control resuelve los impactos de proyectiles antes del contacto. Si un impacto derrota al jefe, fija `Victoria` y termina la actualización sin aplicar daño por contacto ni generar enemigos. El jefe cuenta como una baja y el minijefe suma una baja sin finalizar la partida.

## 6. Enemigos y generación
| Tipo | Función prevista |
| --- | --- |
| Básico | Referencia de salud, velocidad y daño para el combate común. |
| Rápido | Introduce mayor presión mediante una velocidad superior a la del básico. |
| Tanque | Requiere más impactos gracias a una salud superior a la del básico. Y una velocidad menor a la del enemigo basico |
| Minijefe | Encuentro de mayor resistencia y presión en momentos programados. No genera cofres. |
| Jefe final | Encuentro cuya derrota permite ganar la partida. |

El comportamiento base es la persecución hacia la posición del jugador. Se normaliza la dirección de persecución únicamente cuando la distancia es distinta de cero. Los atributos concretos se ajustarán mediante pruebas.

El arreglo fijo `Partida::planOleadas` contiene la secuencia provisional. Cada fila indica un instante absoluto de simulación y hasta seis grupos `{tipo, cantidad}`. Los grupos se procesan de izquierda a derecha y las posiciones vacías quedan con cantidad cero. Un tipo puede repetirse en varios grupos.

El modelo declara el arreglo fijo `Enemigo::atributosPorTipo` con una fila de vida inicial, rapidez, daño de contacto y radio por cada `TipoEnemigo`. `crearEnemigo()` consulta esa fila al crear una instancia. Los valores se podrán ajustar durante el balance.

| Oleada | Inicio | Grupos en orden de aparición |
| --- | --- | --- |
| 1 | 0 s | 4 básicos → 3 tanques → 2 rápidos → 3 tanques → 5 rápidos |
| 2 | 10 s | 4 básicos, 3 rápidos |
| 3 | 30 s | 2 básicos, 2 rápidos, 2 tanques |
| 4 | 40 s | 1 minijefe |
| 5 | 50 s | 1 jefe |

La generación intenta colocar un enemigo cada 0,5 segundos de simulación. Atiende primero las oleadas anteriores y recorre sus grupos en el orden escrito. Cada turno admite hasta 30 posiciones aleatorias. El enemigo debe quedar completamente dentro del mapa y fuera del círculo de 600 unidades de radio alrededor del jugador. Su centro puede quedar a un máximo de 2400 unidades del jugador, cuatro veces el radio mínimo. Los intentos se sortean en el cuadrado que contiene el anillo, recortado a las posiciones donde el enemigo cabe en el mapa. Si se llena el cupo actual de 10 enemigos simultáneos o se agotan los intentos, la aparición queda pendiente para el siguiente turno. El minijefe y el jefe se programan una sola vez mediante sus filas. Cada oleada se activa a su hora, aunque sus enemigos esperan si quedan grupos pendientes de oleadas anteriores.

Esta versión no compromete ataques a distancia enemigos, fases del jefe ni patrones especiales. Cualquier incorporación de ese tipo debe acordarse expresamente.

## 7. Pantallas, pausa e interfaz

| Pantalla o panel | Contenido y acciones |
| --- | --- |
| Menú principal | Iniciar una partida nueva, abrir Ajustes, Mejores partidas o Estadísticas por jugador y salir del juego. |
| Mejores partidas | Mostrar las partidas registradas de mayor a menor tiempo de supervivencia. |
| Estadísticas por jugador | Consultar por nombre las partidas jugadas, el porcentaje de victorias y el tiempo promedio. |
| Ajustes | Modificar por separado el volumen de música y efectos y regresar. |
| Partida | Escenario, hechicera, enemigos, proyectiles e indicadores. |
| Pausa | Conservar la escena visible y ofrecer Reanudar, Configuración, Reiniciar y Salir al menú. |
| Resultados | Mostrar victoria o derrota, permitir registrar la partida y volver al menú. |


Salir del juego cierra la ventana y termina el ciclo principal. Al salir de `ejecutarJuego()` se liberan los recursos locales, como la fuente y los objetos gráficos.

Los indicadores muestran la vida, el reloj de simulación en segundos enteros, la última oleada iniciada y la cantidad de enemigos derrotados. No se mostrarán experiencia, nivel, dinero ni espacios de equipamiento en la primera version o hasta que se acuerde explicitamente.

Durante la pausa se siguen atendiendo eventos y dibujando la escena y la interfaz. Se detienen el tiempo de partida, el movimiento, las apariciones, los proyectiles y los temporizadores de combate. Al reanudar no se debe aplicar como deltaTime todo el tiempo pasado en pausa.

`Pantalla` distingue `Menu`, `Partida`, `Resultados`, `Ajustes`, `MejoresPartidas` y `EstadisticasPorJugador`. Los paneles secundarios permiten volver al menú. Mejores partidas y Estadísticas por jugador consultan el historial. Ajustes muestra su título y el botón Volver mientras se implementan los volúmenes. Control mantiene `enPausa` junto a la pantalla actual. Si Configuración se abre desde la pausa, el botón Volver regresa a la partida pausada. Reiniciar crea una sesión nueva y Salir al menú abandona la sesión sin registrar un resultado.

## 8. Organización modular y datos

La lógica propia se organiza mediante funciones y estructuras de datos en C++17, distribuidas en archivos `.h` y `.cpp`. Se utiliza SFML para ventana, gráficos, entrada y audio. El uso de tipos de SFML no implica desarrollar una arquitectura propia basada en herencia.

El modelo y la lógica se podrán compilar y probar sin SFML. Posición, dirección y velocidad se representarán con `struct Vector2 { float x; float y; };`. Las operaciones vectoriales se definen como funciones libres en `Vector2.h`. `Jugador`, `Enemigo`, `Proyectil` y `Partida` usarán ese tipo y tipos estándar de C++. Entrada entregará acciones y coordenadas propias al núcleo. Presentación realizará la conversión a tipos gráficos de SFML y la transformación entre pantalla y mundo. Las llamadas a SFML para ventana, eventos, gráficos y sonido quedarán en sus módulos de presentación, entrada y audio. `main()` contendrá únicamente declaraciones y llamadas.

`main()` inicia la ejecución mediante `ejecutarJuego()`. El módulo de control coordina los demás módulos; las funciones reciben los datos que necesitan mediante parámetros y resultados, evitando variables globales de estado.

| Módulo | Responsabilidad |
| --- | --- |
| Control del juego | Gestionar el ciclo principal, las pantallas, la pausa, el inicio y el reinicio. Solicitar el registro al terminar la partida y coordinar las consultas desde el menú. |
| Entrada | Interpretar teclado y ratón y obtener movimiento, apuntado y solicitud de ataque. |
| Entidades y mapa | Actualizar jugador y enemigos, respetar límites y gestionar apariciones. |
| Combate | Gestionar disparos, proyectiles, impactos, daño y temporizadores de ataque e invulnerabilidad. |
| Presentación | Actualizar cámara y animaciones y dibujar escenario, entidades, interfaz y resultados de las consultas del historial. |
| Recursos y audio | Cargar y conservar recursos, reproducir música y efectos y aplicar los volúmenes. |
| Configuración | Leer, validar y guardar las preferencias locales de audio. |
| Historial (`Historial.h` y `Historial.cpp`) | Guardar y leer partidas terminadas en `historial.dat`, ordenar la clasificación por tiempo y calcular estadísticas por jugador con C++ estándar. |


Cada dato tendrá un responsable de actualización: por ejemplo, los temporizadores de ataque e invulnerabilidad pertenecen a combate y no deben reducirse también en entidades. El dibujo no modifica la salud, las apariciones ni el resultado.

### Estructuras principales

| Estructura o enumeración | Información |
| --- | --- |
| `Jugador` | Posición, apuntado, vida, velocidad, defensa, daño, intervalo de ataque, temporizadores y hibtox. |
| `Enemigo` | Tipo, posición, vida, velocidad, daño de contacto, hitbox y actividad. |
| `Proyectil` | Posición, velocidad, daño, duración restante, hitbox y actividad. |
| `Partida` | Nombre del jugador, jugador, enemigos, proyectiles, tiempo de supervivencia, oleada alcanzada, enemigos derrotados, control de apariciones y resultado. |
| `RegistroPartida` | Nombre en un arreglo fijo de caracteres, resultado, tiempo de supervivencia, oleada alcanzada y enemigos derrotados. Se define en Historial. |
| `EstadisticasJugador` | Cantidad de partidas, porcentaje de victorias y tiempo promedio para el nombre consultado. Se define en Historial. |
| Estado de navegación | Pantalla actual y bandera `enPausa`, mantenidas por Control. |
| `Configuracion` | Volumen de música y efectos. |
| `TipoEnemigo` | Básico, rápido, tanque, minijefe y jefe. |
| `Pantalla` | Menú, partida, resultados, ajustes, mejores partidas y estadísticas por jugador. |
| `ResultadoPartida` | En curso, victoria o derrota. |


Las entidades de cantidad variable se almacenan en `std::vector`. Reiniciar restablece los datos de sesión, pero conserva configuración y recursos. Los recursos se mantienen vivos mientras los objetos gráficos y de audio los utilicen.


### Ciclo de actualización previsto

1. Leer eventos de ventana e interfaz y procesar las transiciones solicitadas. Si se abre una consulta desde el menú, Control solicita a Historial la lectura y el cálculo, y entrega los datos a Presentación.
2. Si hay una partida en curso y sin pausa, obtener las acciones del jugador y avanzar su simulación usando `deltaTime`.
3. Actualizar movimiento, apariciones, ataques y colisiones, respetando las dependencias entre operaciones y sin actualizar dos veces un mismo temporizador.
4. Determinar el resultado. Al pasar de `EnCurso` a `Victoria` o `Derrota`, Control muestra el resultado y solicita el nombre. Al confirmar con Enter, construye un `RegistroPartida` e intenta guardarlo una sola vez.
5. Actualizar la presentación pertinente y dibujar la pantalla actual.

Para determinar el resultado, se aplica el orden de impactos y daño por contacto descrito en la sección 5.5.

## 9. Presentación y recursos multimedia

La dirección visual prevista es una ambientación fantástica en pixel art con una hechicera como personaje principal. Los tamaños de sprites, resolución interna, escala y velocidad de animación se definirán durante la producción de recursos.

La cámara sigue al jugador mediante `sf::View` y detiene su centro antes de mostrar espacio fuera del mapa. Un contorno marca los límites del escenario. El zoom solicitado es 1,8 y se limita para que la vista quepa en ambos ejes. Con la vista inicial de 1980 × 1080, el área visible es de 3564 × 1944 unidades. La conversión del cursor usa la vista del mundo y los indicadores y el mensaje de derrota se dibujan con la vista de la ventana.

Se utilizarán recursos provisionales mientras se verifica la lógica. Su sustitución por recursos finales no debe exigir cambiar las reglas de combate.

Los recursos finales cargados por el juego corresponden a `assets/`; los originales editables, a `art-source/`. Las rutas y la distribución del ejecutable deben permitir ejecutar el juego sin depender de ubicaciones personales del equipo de desarrollo.

La música y los efectos tienen controles de volumen independientes. Debe ser posible reproducir los efectos necesarios durante la música. Ante un recurso imprescindible ausente o inválido, el programa debe informar del problema y evitar continuar utilizando un recurso sin cargar; la política concreta de recuperación o cierre se definirá durante la implementación.

Mientras se preparan los sprites, los enemigos se dibujan como círculos. Presentación asigna el color por tipo: cian al básico, naranja al rápido, azul al tanque, magenta al minijefe y rojo al jefe.

## 10. Preferencias y persistencia

### Historial binario

El módulo Historial guarda las partidas terminadas en `historial.dat` y procesa sus consultas. Tras la victoria o la derrota, se solicita un nombre de hasta 31 caracteres ASCII imprimibles. Enter confirma si el nombre contiene algún carácter distinto de un espacio. Cerrar la ventana antes de confirmar descarta ese registro. Se usa `std::ofstream` con `std::ios::binary | std::ios::app` para añadirlo al archivo del directorio de trabajo. Al abrir cualquiera de las dos consultas se lee el archivo con `std::ifstream` en modo `std::ios::binary`, un registro completo por llamada a `read()`. Si falta, se presenta un historial vacío. Mejores partidas muestra siete filas por página y permite pasar con Re Pág y Av Pág. Estadísticas compara el nombre exacto, incluidas las mayúsculas, al pulsar Enter. Los errores de lectura o escritura se comunican y los registros truncados se rechazan.

```cpp
struct RegistroPartida
{
    char nombreJugador[32];
    ResultadoPartida resultado;
    float tiempoSupervivencia;
    std::int32_t oleadaAlcanzada;
    std::int32_t enemigosDerrotados;
};
```

El nombre debe dejar espacio para el terminador. Mahou escribe la estructura completa con una sola llamada a `write()` de tamaño `sizeof(RegistroPartida)`. En la compilación de Windows cada registro ocupa 48 bytes. Ese tamaño se comprueba al compilar para conservar el formato de los registros previos. El tiempo se mide en segundos de simulación, la oleada es la última iniciada y el contador de enemigos aumenta al retirarlos por derrota. La sesión activa permanece en memoria.

### Preferencias de audio

El archivo de preferencias guarda `volumenMusica` y `volumenEfectos`, dentro del rango de 0 a 100. Al iniciar, se intenta leer el archivo local. Si está ausente o contiene datos inválidos, se aplican valores predeterminados a los datos afectados.

Los cambios de volumen se aplican a la reproducción. Al salir se conservan las preferencias; también se contempla guardarlas al confirmar cambios. El formato, la ruta, los valores predeterminados y el momento concreto de escritura se definirán al implementar configuración.

Un fallo de escritura debe comunicarse sin afirmar que las preferencias se guardaron correctamente. No se serializa `Partida`, ni se escriben directamente en binario estructuras que contengan vectores o recursos de SFML.

## 11. Comprobaciones de referencia

El plan académico de pruebas es la referencia de validación. El diseño debe permitir comprobar, entre otros, estos comportamientos:

- Una nueva sesión empieza con vida completa, tiempo cero y controles de generación reiniciados.
- A 200 unidades por segundo, un movimiento recto de 0,5 segundos recorre 100 unidades si no encuentra un límite; la diagonal no aumenta la rapidez.
- Un ataque de daño 20 deja en 30 la vida de un enemigo que tenía 50 y desactiva el proyectil que impactó.
- Con defensa 5, un daño de contacto 20 produce inicialmente un daño neto de 15.
- El cursor mantiene un apuntado correcto con la cámara desplazada.
- La pausa congela la simulación y permite reanudar sin saltos temporales.
- Cada aparición especial se produce únicamente las veces programadas.
- La victoria y la derrota conducen a resultados y permiten reiniciar sin residuos de la sesión anterior.
- Los volúmenes 30 y 70 se recuperan tras cerrar y abrir; datos inválidos recurren a valores predeterminados.
Los números de estos ejemplos son datos de prueba, no estadísticas definitivas del juego.

## 12. Prototipos de la lógica y procesos

Los parámetros sin `&` se pasan por valor. Una referencia mutable (`&`) permite modificar el dato y una referencia constante (`const T&`) permite consultarlo. El retorno `void` indica que la función no devuelve un valor.

### Prototipos implementados

| Clasificación | Prototipo completo | Paso de parámetros y resultado |
| --- | --- | --- |
| Coordinar | `void ejecutarJuego();` | Sin parámetros. `main()` la llama para coordinar eventos, navegación, pausa, actualización y dibujo. |
| Ingresar | `Vector2 obtenerDireccionMovimiento();` | Sin parámetros. Devuelve la dirección normalizada obtenida de WASD. |
| Ingresar | `Vector2 convertirCursorAlMundo(const sf::RenderWindow& ventana, const Presentacion& presentacion, sf::Vector2i cursorPixel);` | Ventana y presentación por referencia constante, píxel por valor. Convierte el cursor usando la cámara del mundo. |
| Actualizar | `void actualizarCamara(Presentacion& presentacion, const Partida& partida);` | Presentación por referencia mutable y partida por referencia constante. Centra la cámara en el jugador dentro de los límites del mapa. |
| Calcular | `Vector2 obtenerApuntado(const Jugador& jugador, Vector2 cursor);` | Jugador por referencia constante y cursor por valor. Devuelve la dirección hacia el cursor o conserva la anterior si coincide con el jugador. |
| Calcular | `constexpr float productoEscalar(Vector2 a, Vector2 b);` | Vectores por valor. Devuelve su producto escalar. |
| Calcular | `constexpr float longitudCuadrada(Vector2 vector);` | Vector por valor. Devuelve el cuadrado de su longitud. |
| Calcular | `inline float longitud(Vector2 vector);` | Vector por valor. Devuelve su longitud. |
| Calcular | `constexpr Vector2 sumarVectores(Vector2 a, Vector2 b);` | Vectores por valor. Devuelve su suma. |
| Calcular | `constexpr Vector2 restarVectores(Vector2 a, Vector2 b);` | Vectores por valor. Devuelve el resultado de restar el segundo al primero. |
| Calcular | `constexpr Vector2 escalarVector(Vector2 vector, float factor);` | Vector y factor por valor. Devuelve el vector multiplicado por el factor. |
| Calcular | `constexpr Vector2 dividirVector(Vector2 vector, float divisor);` | Vector y divisor por valor. Devuelve el vector dividido por un escalar distinto de cero. |
| Calcular | `Enemigo crearEnemigo(TipoEnemigo tipo, Vector2 posicion);` | Tipo y posición por valor. Devuelve un enemigo inicializado con los atributos de su tipo. |
| Actualizar | `void actualizarJugador(Partida& partida, Vector2 direccion, float deltaTime);` | Partida por referencia mutable, dirección y tiempo por valor. Actualiza y limita la posición del jugador. |
| Actualizar | `void actualizarEnemigos(Partida& partida, float deltaTime);` | Partida por referencia mutable y tiempo por valor. Actualiza la persecución. |
| Actualizar | `void actualizarOleadas(Partida& partida, float deltaTime);` | Avanza el reloj y activa las filas alcanzadas del arreglo fijo. |
| Actualizar | `void actualizarGeneracion(Partida& partida, float deltaTime, std::mt19937& generador);` | Partida y generador por referencia mutable, tiempo por valor. Comprueba el intervalo, el cupo y la posición, y agrega un enemigo con `push_back` si encuentra un lugar válido. |
| Actualizar | `void crearProyectil(Partida& partida, Vector2 direccionDisparo);` | Partida por referencia mutable y dirección por valor. Agrega un proyectil con `push_back`. |
| Decidir | `bool tocaPared(Vector2 posicion, Vector2 tamanoEscena);` | Ambos parámetros por valor. Devuelve si el proyectil toca un borde. Es auxiliar interna de Combate. |
| Calcular | `float avanceHastaImpacto(Vector2 inicio, Vector2 tramo, const Enemigo& enemigo);` | Inicio y tramo por valor, enemigo por referencia constante. Devuelve dónde ocurre el impacto dentro del tramo. Un valor mayor que 1 queda fuera del recorrido. Es auxiliar interna de Combate. |
| Actualizar | `bool actualizarProyectiles(Partida& partida, float deltaTime);` | Partida por referencia mutable y tiempo por valor. Actualiza los proyectiles, aplica impactos y retira con `erase` los proyectiles inactivos y los enemigos derrotados. Suma una baja al retirar cada enemigo derrotado. Devuelve `true` si el jefe cayó en esta actualización. |
| Decidir | `bool colisionanCirculos(Vector2 centroA, float radioA, Vector2 centroB, float radioB);` | Centros y radios por valor. Devuelve si las áreas se tocan o solapan. |
| Actualizar | `void actualizarDanioContacto(Partida& partida, float deltaTime);` | Partida por referencia mutable y tiempo por valor. Actualiza la invulnerabilidad y usa `colisionanCirculos()` para aplicar como máximo un golpe por actualización. |
| Actualizar | `void cambiarPausa(bool& enPausa, bool nuevoEstado, sf::Clock& relojFotograma);` | Recibe la bandera y el reloj por referencia mutable y el nuevo estado por valor. Reinicia el reloj del fotograma. Es interna de Control. |
| Actualizar | `void reiniciarPartida(Partida& partida);` | Restablece la sesión por referencia mutable, conserva el tamaño del mapa y centra al jugador. Es interna de Control. |
| Decidir | `Pantalla seleccionarPantalla(const sf::RenderWindow& ventana, Pantalla pantalla, sf::Vector2i cursorPixel);` | Ventana por referencia constante. Recibe la pantalla y el píxel por valor y devuelve la pantalla correspondiente al clic. |
| Decidir | `bool seleccionoSalirDelJuego(const sf::RenderWindow& ventana, sf::Vector2i cursorPixel);` | Devuelve si el clic cae en el botón de salida. Control cierra la ventana. |
| Decidir | `OpcionPausa seleccionarOpcionPausa(const sf::RenderWindow& ventana, sf::Vector2i cursorPixel);` | Devuelve la opción pulsada en el panel. `ejecutarJuego()` ejecuta la acción y mantiene la bandera `enPausa`. |
| Mostrar | `void dibujarPartida(sf::RenderWindow& ventana, const Partida& partida, Presentacion& presentacion, const std::string& nombreJugador, const std::string& mensajeRegistro, bool enPausa);` | Ventana y presentación por referencia mutable. Partida por referencia constante. Dibuja la escena, el panel de pausa o el resultado. |
| Mostrar | `Presentacion prepararPresentacion(const sf::RenderWindow& ventana, const Partida& partida);` | Ventana y partida por referencia constante. Devuelve las figuras, la fuente y la cámara inicial. |

`ejecutarJuego()` llama a `cambiarPausa()` al soltar Esc y al reanudar o reiniciar desde el panel. La función cambia `enPausa` y reinicia el reloj del fotograma. El ciclo solo actualiza la simulación si la pantalla es `Partida` y `enPausa` es falso. `seleccionarOpcionPausa()` identifica el botón y `reiniciarPartida()` restablece la sesión desde el menú o la pausa.

### Prototipos previstos de configuración

`Configuracion` ya declara `volumenMusica` y `volumenEfectos`, ambos con valor inicial 70. Las siguientes interfaces están previstas.

| Clasificación | Prototipo | Entrada y resultado |
| --- | --- | --- |
| Decidir | `bool volumenValido(int volumen);` | Recibe el volumen por valor y comprueba que esté entre 0 y 100. |
| Archivo | `Configuracion leerConfiguracion(const std::string& ruta);` | Recibe la ruta por referencia constante y devuelve las preferencias, con valores predeterminados cuando falten o sean inválidas. |
| Archivo | `bool guardarConfiguracion(const std::string& ruta, const Configuracion& configuracion);` | Recibe ambos datos por referencia constante y devuelve si el guardado fue correcto. |
| Actualizar | `void aplicarVolumenes(Audio& audio, const Configuracion& configuracion);` | Modifica los recursos de audio usando las preferencias recibidas por referencia constante. |

### Otros prototipos previstos en el perfil

Estos contratos describen las interfaces previstas para las siguientes etapas.

`EntradaPartida` contiene la dirección de movimiento, las coordenadas de apuntado y la solicitud de ataque. `PlanificarOleada` contiene el instante de inicio y el arreglo fijo de `GrupoOleada`. Cada grupo indica tipo y cantidad. `EstadisticasJugador` contiene un entero para la cantidad de partidas y dos valores decimales para el porcentaje de victorias y el tiempo promedio.

| Clasificación | Prototipo | Entrada y resultado |
| --- | --- | --- |
| Actualizar | `void actualizarMovimiento(Partida& partida, const EntradaPartida& entrada, float deltaTime);` | Actualiza las posiciones y aplica los límites del mapa. |
| Actualizar | `bool aplicarDanioContacto(Jugador& jugador, const Enemigo& enemigo);` | Aplica daño si procede y devuelve si hubo un golpe. |
| Actualizar | `void actualizarInvulnerabilidad(Jugador& jugador, float deltaTime);` | Reduce el temporizador hasta cero. |
| Actualizar | `void agregarEnemigo(Partida& partida, const Enemigo& enemigo);` | Inserta un enemigo en el vector con `push_back`. |
| Actualizar | `void agregarProyectil(Partida& partida, const Proyectil& proyectil);` | Inserta un proyectil en el vector con `push_back`. |
| Actualizar | `void retirarInactivos(Partida& partida);` | Elimina de los vectores enemigos y proyectiles inactivos con `erase`. |
| Decidir | `ResultadoPartida determinarResultado(const Partida& partida);` | Devuelve el resultado a partir de la vida del jugador y el estado del jefe. |
| Mostrar | `void mostrarPartida(const Partida& partida);` | Dibuja el estado recibido. |

### Prototipos del historial

| Módulo | Clasificación | Prototipo | Paso de parámetros y resultado |
| --- | --- | --- | --- |
| Entrada | Actualizar | `void actualizarNombreJugador(std::string& nombre, char32_t caracter);` | Edita el nombre por referencia según el carácter recibido por valor. |
| Historial | Calcular | `RegistroPartida construirRegistroPartida(const std::string& nombre, const Partida& partida);` | Recibe el nombre y la partida por referencia constante y copia los datos al registro. |
| Historial | Archivo | `bool registrarPartida(const std::string& ruta, const RegistroPartida& registro);` | Ruta y registro por referencia constante. Devuelve si la escritura fue correcta. |
| Historial | Archivo | `bool leerHistorial(const std::string& ruta, std::vector<RegistroPartida>& registros);` | Ruta por referencia constante y vector por referencia mutable. Devuelve si la lectura fue válida. |
| Historial | Calcular | `std::vector<RegistroPartida> ordenarMejoresPartidas(std::vector<RegistroPartida> registros);` | Recibe el vector por valor y devuelve la tabla ordenada por tiempo descendente. |
| Historial | Calcular | `EstadisticasJugador calcularEstadisticas(const std::vector<RegistroPartida>& registros, const std::string& nombre);` | Registros y nombre por referencia constante. Devuelve la cantidad de partidas, el porcentaje de victorias y el tiempo promedio. |
| Presentación | Mostrar | `void mostrarMejoresPartidas(sf::RenderWindow& ventana, const Presentacion& presentacion, const std::vector<RegistroPartida>& registros, std::size_t pagina, bool historialValido);` | Recibe los registros ordenados por referencia constante y dibuja la página solicitada o el estado de lectura. |
| Presentación | Mostrar | `void mostrarEstadisticas(sf::RenderWindow& ventana, const Presentacion& presentacion, const std::string& nombre, const EstadisticasJugador* estadisticas, bool historialValido);` | Dibuja el nombre consultado y el resumen si el puntero apunta a un resultado. También muestra errores de lectura. |

### Pseudocódigo de la colisión circular

Esta comprobación se usa para el contacto entre el jugador y un enemigo.

```text
Recibir centroA, radioA, centroB y radioB
  dx = centroA.x - centroB.x
  dy = centroA.y - centroB.y
  devolver dx² + dy² <= (radioA + radioB)²
```

### Pseudocódigo del daño con invulnerabilidad

```text
Recibir partida y deltaTime
  tiempoInvulnerabilidad = máximo(0, tiempoInvulnerabilidad - deltaTime)
  si tiempoInvulnerabilidad es mayor que 0, terminar
  recorrer los enemigos de la partida
    si el círculo del enemigo toca el círculo del jugador
      vidaActual = máximo(0, vidaActual - enemigo.danoContacto)
      si vidaActual es mayor que 0, iniciar 1 segundo de invulnerabilidad
      terminar la función

En el controlador, si vidaActual llega a 0
  fijar resultado en Derrota
  congelar la simulación y seguir dibujando la escena
```

### Pseudocódigo de las oleadas

Control llama a estas funciones mientras avanza la simulación de la partida.

```text
actualizarOleadas(partida, deltaTime)
  sumar deltaTime al reloj de partida
  mientras oleadaActual sea menor que el tamaño de planOleadas
    consultar planOleadas[oleadaActual]
    si todavía no llegó su instante de inicio, terminar
    copiar sus grupos a aparicionesPendientes[oleadaActual]
    aumentar oleadaActual

actualizarGeneracion(partida, deltaTime, generador)
  descontar deltaTime al temporizador de generación
  si aún queda tiempo, terminar
  reiniciar el temporizador a 0,5 segundos
  si se alcanzó el cupo de enemigos, terminar
  recorrer las filas activadas de aparicionesPendientes en orden
    recorrer los grupos de la fila en orden
      si la cantidad del grupo es mayor que cero
        intentar generarEnemigo con el tipo del grupo
        si se agregó, descontar uno de la cantidad del grupo
        terminar el turno
```

### Pseudocódigo de las consultas del historial

```text

ordenarMejoresPartidas(registros por valor)
  recorrer la copia desde la segunda partida
    guardar la partida actual y su posición
    mientras haya una partida anterior con tiempo estrictamente menor
      desplazar la partida anterior una posición a la derecha
      retroceder la posición
    insertar la partida guardada en esa posición
  devolver la copia ordenada

calcularEstadisticas(registros, nombre)
  iniciar conteo, victorias y suma de tiempos en 0
  recorrer los registros del nombre consultado
    sumar 1 al conteo y acumular el tiempo de supervivencia
    si el resultado es Victoria, sumar 1 a las victorias
  si el conteo es 0, devolver cero en los tres campos
  devolver conteo, 100 × victorias / conteo y suma de tiempos / conteo
```

## 13. Pruebas de historial y cronograma

| Caso | Datos y procedimiento | Resultado esperado |
| --- | --- | --- |
| Historial binario | Registrar una victoria de Ana de 90 s, oleada 4 y 12 enemigos. Cerrar y reabrir. | Aparece un único registro con los cinco campos intactos. |
| Mejores partidas | Guardar partidas en orden de 45, 90 y 60 s. | El menú muestra 90, 60 y 45 s. |
| Estadísticas | Ana tiene victoria de 90 s, derrota de 45 s y victoria de 60 s. Luis tiene una derrota de 120 s. | Ana tiene 3 partidas, 66,67 % de victorias y 65 s de promedio. |
| Empate en mejores partidas | Registrar Ana 60 s, Luis 90 s y Eva 60 s, en ese orden. | Se muestra Luis, Ana y Eva. Ana se mantiene antes que Eva. |
| Registro truncado | Añadir un byte sobrante al final de una copia del archivo. | La lectura devuelve error y la consulta informa del problema. |
| Historial vacío | Abrir las consultas sin archivo o con un nombre sin coincidencias. | Tabla vacía o tres estadísticas en cero, según la consulta. |

| Semana | Entregable |
| --- | --- |
| 1 | Perfil corregido y modelo en C++ independiente de SFML, con movimiento y límites comprobables. |
| 2 | Combate, colisiones, invulnerabilidad y programación de oleadas con pruebas de lógica. |
| 3 | Lógica completa, victoria y derrota, historial binario y las dos consultas disponibles desde el menú. |
| 4 | Animaciones, música y efectos tras completar el entregable de la semana 3. Pruebas integradas y preparación de la defensa. Si falta tiempo, reducir la producción multimedia. |

## 14. Decisiones pendientes

Estas cuestiones deben concretarse antes de implementar o validar su comportamiento correspondiente:

| Aspecto | Decisión necesaria |
| --- | --- |
| Entrada de disparo | Pulsación individual o disparo sostenido mientras se mantiene el botón. |
| Mapa y cámara | Ajuste de las dimensiones provisionales y de la resolución tras las pruebas de partida. |
| Balance | Atributos iniciales del jugador y enemigos, proyectiles e invulnerabilidad. |
| Apariciones | Intervalos, cantidades, posiciones, número de minijefes y momento del jefe final. |
| Ajustes | Controles de volumen y momento de guardado de cambios. |
| Configuración | Ruta, formato de archivo y volúmenes predeterminados. |
| Recursos | Dimensiones gráficas, animaciones, recursos imprescindibles y manejo de fallos de carga. |

Resolver una cuestión de esta tabla concreta la versión académica; no autoriza incorporar sistemas del diseño ampliado. Las modificaciones importantes se registrarán también en `Decisiones.md`
