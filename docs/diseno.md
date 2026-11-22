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

Los límites deben mantener dentro del mapa el área de colisión de la hechicera, considerando su radio. El tamaño del mapa, la posición inicial y los límites de cámara se definirán durante la implementación.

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

En el prototipo, el jugador empieza con 100 puntos de vida y cada blanco inflige 20 por contacto. La vida se limita a un mínimo de cero.

## 5.5. Finalización

La victoria corresponde a la derrota del jefe final; la derrota, a la vida del jugador igual a cero. Una vez fijado el resultado, no se siguen actualizando el combate ni el tiempo de la sesión.

El prototipo inicia en `EnCurso` y pasa a `Derrota` al agotar la vida. La ventana conserva la escena congelada, muestra el mensaje «Derrota» y sigue atendiendo el evento de cierre.

La prioridad cuando ambos hechos ocurran en una misma actualización está pendiente de decisión y deberá fijarse antes de cerrar las pruebas de finalización.

## 6. Enemigos y generación
| Tipo | Función prevista |
| --- | --- |
| Básico | Referencia de salud, velocidad y daño para el combate común. |
| Rápido | Introduce mayor presión mediante una velocidad superior a la del básico. |
| Tanque | Requiere más impactos gracias a una salud superior a la del básico. Y una velocidad menor a la del enemigo basico |
| Minijefe | Encuentro de mayor resistencia y presión en momentos programados. No genera cofres. |
| Jefe final | Encuentro cuya derrota permite ganar la partida. |

El comportamiento base es la persecución hacia la posición del jugador. Se normaliza la dirección de persecución únicamente cuando la distancia es distinta de cero. Los atributos concretos se ajustarán mediante pruebas.

Las oleadas dependen del tiempo de partida, de un temporizador para la siguiente aparición y de los controles de apariciones especiales. No deben generarse enemigos una vez por fotograma solo porque se haya superado un umbral temporal.

La generación preliminar de enemigos comunes intenta colocar un enemigo cada 2 segundos de simulación. Cada turno acepta hasta 30 posiciones aleatorias. El enemigo debe quedar completamente dentro del mapa y fuera de un círculo centrado en el jugador, con radio provisional de 350 unidades. Si se agotan los intentos, se esperan otros 2 segundos antes de volver a intentar. Si ya hay 10 enemigos simultáneos, se omite el turno.

`minijefesGenerados` y `jefeGenerado` permiten registrar las apariciones especiales realizadas. El número de minijefes, sus momentos de aparición, las cantidades por oleada y la ubicación de generación quedan pendientes.

Esta versión no compromete ataques a distancia enemigos, fases del jefe ni patrones especiales. Cualquier incorporación de ese tipo debe acordarse expresamente.

## 7. Pantallas, pausa e interfaz

| Pantalla o panel | Contenido y acciones |
| --- | --- |
| Menú principal | Iniciar partida, acceder a ajustes y salir. |
| Ajustes | Modificar por separado el volumen de música y efectos y regresar. |
| Partida | Escenario, hechicera, enemigos, proyectiles e indicadores. |
| Pausa | Conservar la escena visible y permitir reanudar. |
| Resultados | Mostrar victoria o derrota y permitir reiniciar o volver al menú. |


Los indicadores deben mostrar al menos la vida del personaje y el tiempo transcurrido. No se mostrarán experiencia, nivel, dinero ni espacios de equipamiento en la primera version o hasta que se acuerde explicitamente.

Durante la pausa se siguen atendiendo eventos y dibujando la escena y la interfaz. Se detienen el tiempo de partida, el movimiento, las apariciones, los proyectiles y los temporizadores de combate. Al reanudar no se debe aplicar como deltaTime todo el tiempo pasado en pausa.

`Pantalla` distingue menú, partida y resultados; `EstadoJuego::enPausa` representa la pausa de la sesión. La forma de representar la apertura de ajustes se definirá al implementar la navegación, sin reutilizar la pausa de partida para un significado distinto.

## 8. Organización modular y datos

La lógica propia se organiza mediante funciones y estructuras de datos en C++17, distribuidas en archivos `.h` y `.cpp`. Se utiliza SFML para ventana, gráficos, entrada y audio. El uso de tipos de SFML no implica desarrollar una arquitectura propia basada en herencia.

El modelo y la lógica se podrán compilar y probar sin SFML. Posición, dirección y velocidad se representarán con `struct Vector2 { float x; float y; };`. `Jugador`, `Enemigo`, `Proyectil` y `Partida` usarán ese tipo y tipos estándar de C++. Entrada entregará acciones y coordenadas propias al núcleo. Presentación realizará la conversión a tipos gráficos de SFML y la transformación entre pantalla y mundo. Las llamadas a SFML para ventana, eventos, gráficos y sonido quedarán en sus módulos de presentación, entrada y audio. `main()` contendrá únicamente declaraciones y llamadas.

`main()` inicia la ejecución mediante `ejecutarJuego()`. El módulo de control coordina los demás módulos; las funciones reciben los datos que necesitan mediante parámetros y resultados, evitando variables globales de estado.

| Módulo | Responsabilidad |
| --- | --- |
| Control del juego | Gestionar el ciclo principal, las pantallas, la pausa, el inicio, reinicio y finalización. |
| Entrada | Interpretar teclado y ratón y obtener movimiento, apuntado y solicitud de ataque. |
| Entidades y mapa | Actualizar jugador y enemigos, respetar límites y gestionar apariciones. |
| Combate | Gestionar disparos, proyectiles, impactos, daño y temporizadores de ataque e invulnerabilidad. |
| Presentación | Actualizar cámara y animaciones y dibujar escenario, entidades e interfaz. |
| Recursos y audio | Cargar y conservar recursos, reproducir música y efectos y aplicar los volúmenes. |
| Configuración | Leer, validar y guardar las preferencias locales de audio. |
| Historial | Registrar partidas terminadas y calcular mejores partidas y estadísticas. |


Cada dato tendrá un responsable de actualización: por ejemplo, los temporizadores de ataque e invulnerabilidad pertenecen a combate y no deben reducirse también en entidades. El dibujo no modifica la salud, las apariciones ni el resultado.

### Estructuras principales

| Estructura o enumeración | Información |
| --- | --- |
| `Jugador` | Posición, apuntado, vida, velocidad, defensa, daño, intervalo de ataque, temporizadores y hibtox. |
| `Enemigo` | Tipo, posición, vida, velocidad, daño de contacto, hitbox y actividad. |
| `Proyectil` | Posición, velocidad, daño, duración restante, hitbox y actividad. |
| `Partida` | Jugador, enemigos, proyectiles, tiempo, control de apariciones y resultado. |
| `EstadoJuego` | Pantalla actual y pausa. |
| `Configuracion` | Volumen de música y efectos. |
| `TipoEnemigo` | Básico, rápido, tanque, minijefe y jefe. |
| `Pantalla` | Menú, partida y resultados. |
| `ResultadoPartida` | En curso, victoria o derrota. |


Las entidades de cantidad variable se almacenan en `std::vector`. Reiniciar restablece los datos de sesión, pero conserva configuración y recursos. Los recursos se mantienen vivos mientras los objetos gráficos y de audio los utilicen.


### Ciclo de actualización previsto

1. Leer eventos de ventana e interfaz y procesar las transiciones solicitadas.
2. Si hay una partida en curso y sin pausa, obtener las acciones del jugador y avanzar su simulación usando `deltaTime`.
3. Actualizar movimiento, apariciones, ataques y colisiones, respetando las dependencias entre operaciones y sin actualizar dos veces un mismo temporizador.
4. Determinar el resultado y cambiar a resultados cuando corresponda.
5. Actualizar la presentación pertinente y dibujar la pantalla actual.

El orden exacto dentro de la simulación se concretará al implementar el bucle. Debe ser consistente y permitir aplicar la regla que se acuerde para una victoria y derrota simultáneas.

## 9. Presentación y recursos multimedia

La dirección visual prevista es una ambientación fantástica en pixel art con una hechicera como personaje principal. Los tamaños de sprites, resolución interna, escala y velocidad de animación se definirán durante la producción de recursos.

La cámara sigue al personaje mediante `sf::View`; el apuntado utiliza esa misma vista para convertir las coordenadas del cursor. El dibujo de la interfaz debe utilizar coordenadas adecuadas para mantenerse legible e independiente del desplazamiento del mundo.

Se utilizarán recursos provisionales mientras se verifica la lógica. Su sustitución por recursos finales no debe exigir cambiar las reglas de combate.

Los recursos finales cargados por el juego corresponden a `assets/`; los originales editables, a `art-source/`. Las rutas y la distribución del ejecutable deben permitir ejecutar el juego sin depender de ubicaciones personales del equipo de desarrollo.

La música y los efectos tienen controles de volumen independientes. Debe ser posible reproducir los efectos necesarios durante la música. Ante un recurso imprescindible ausente o inválido, el programa debe informar del problema y evitar continuar utilizando un recurso sin cargar; la política concreta de recuperación o cierre se definirá durante la implementación.

## 10. Preferencias y persistencia

### Historial binario

Al pasar de `EnCurso` a `Victoria` o `Derrota`, el programa añade un único registro a `historial.bin`. El guardado se intenta en la transición de resultado. El archivo se consulta al abrir las opciones de historial del menú. Si falta, se presenta un historial vacío. Los errores de lectura o escritura se comunican y los registros truncados se rechazan.

```cpp
struct RegistroPartida
{
    char nombreJugador[32];
    ResultadoPartida resultado;
    float tiempoSupervivencia;
    int oleadaAlcanzada;
    int enemigosDerrotados;
};
```

El nombre debe dejar espacio para el terminador. El registro usa campos de tamaño fijo en el archivo y se serializa campo por campo para evitar depender del relleno del struct. El tiempo se mide en segundos de simulación, la oleada es la última iniciada y el contador de enemigos aumenta al retirarlos por derrota. La sesión activa permanece en memoria.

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

Los siguientes contratos se proponen para la revisión del perfil. Los parámetros sin `&` se pasan por valor, `&` permite modificar el dato y `const &` presta acceso de lectura. Los tipos de la tabla son propios del programa o de la biblioteca estándar.

`EntradaPartida` contiene la dirección de movimiento, las coordenadas de apuntado y la solicitud de ataque. `PlanOleada` contiene el instante de inicio y las cantidades por tipo de enemigo. `EstadisticasJugador` contiene un entero para la cantidad de partidas y dos valores decimales para el porcentaje de victorias y el tiempo promedio.

| Clasificación | Prototipo | Entrada y resultado |
| --- | --- | --- |
| Ingresar | `EntradaPartida leerEntrada(const EstadoJuego& estado);` | Lee las acciones y devuelve movimiento, apuntado y solicitud de ataque. |
| Calcular | `void actualizarMovimiento(Partida& partida, const EntradaPartida& entrada, float deltaTime);` | Actualiza las posiciones y aplica los límites del mapa. |
| Decidir | `bool colisionanCirculos(Vector2 centroA, float radioA, Vector2 centroB, float radioB);` | Devuelve si las áreas se tocan o solapan. |
| Calcular | `bool aplicarDanioContacto(Jugador& jugador, const Enemigo& enemigo);` | Aplica daño si procede y devuelve si hubo un golpe. |
| Calcular | `void actualizarInvulnerabilidad(Jugador& jugador, float deltaTime);` | Reduce el temporizador hasta cero. |
| Calcular | `void agregarEnemigo(Partida& partida, const Enemigo& enemigo);` | Inserta un enemigo en el vector con `push_back`. |
| Calcular | `void agregarProyectil(Partida& partida, const Proyectil& proyectil);` | Inserta un proyectil en el vector con `push_back`. |
| Calcular | `void actualizarProyectiles(Partida& partida, float deltaTime);` | Desplaza proyectiles, resuelve impactos y marca entidades inactivas. |
| Calcular | `void retirarInactivos(Partida& partida);` | Elimina de los vectores enemigos y proyectiles inactivos con `erase`. |
| Decidir | `void actualizarOleadas(Partida& partida, const std::vector<PlanOleada>& plan, float deltaTime, std::mt19937& generador);` | Consulta el plan, actualiza el reloj y genera enemigos cuando corresponde. |
| Decidir | `ResultadoPartida determinarResultado(const Partida& partida);` | Devuelve el resultado a partir de la vida del jugador y el estado del jefe. |
| Archivo | `bool registrarPartida(const std::string& ruta, const RegistroPartida& registro);` | Añade un registro binario y devuelve si se escribió correctamente. |
| Archivo | `bool leerHistorial(const std::string& ruta, std::vector<RegistroPartida>& registros);` | Carga los registros por referencia y devuelve si la lectura fue válida. |
| Calcular | `std::vector<RegistroPartida> ordenarMejoresPartidas(std::vector<RegistroPartida> registros);` | Ordena la copia por tiempo descendente y devuelve la tabla. |
| Calcular | `EstadisticasJugador calcularEstadisticas(const std::vector<RegistroPartida>& registros, const std::string& nombre);` | Devuelve partidas jugadas, porcentaje de victorias y tiempo promedio del nombre consultado. |
| Mostrar | `void mostrarPartida(const Partida& partida);` | Dibuja el estado recibido. |
| Mostrar | `void mostrarMejoresPartidas(const std::vector<RegistroPartida>& registros);` | Presenta la tabla ordenada desde el menú. |
| Mostrar | `void mostrarEstadisticas(const EstadisticasJugador& estadisticas);` | Presenta los resultados del cálculo desde el menú. |

```text
Colisión circular
  dx = centroA.x - centroB.x
  dy = centroA.y - centroB.y
  devolver dx² + dy² <= (radioA + radioB)²

Daño de contacto e invulnerabilidad
  reducir el tiempo de invulnerabilidad hasta un mínimo de 0
  si el tiempo sigue siendo mayor que 0, terminar
  recorrer los enemigos activos
    si su círculo toca al jugador
      daño = máximo(0, daño de contacto - defensa del jugador)
      si daño es mayor que 0
        vida = máximo(0, vida - daño)
        si vida es mayor que 0, iniciar 1 segundo de invulnerabilidad
        terminar el recorrido

Programación de oleadas
  si la partida está pausada o terminada, terminar
  acumular deltaTime en el reloj de partida
  para cada oleada pendiente cuyo instante programado ya se alcanzó
    actualizar la oleada alcanzada y registrar sus enemigos pendientes
    marcar la oleada como iniciada una sola vez
  al vencer el temporizador de generación
    si hay cupo, intentar hasta 30 posiciones para el siguiente enemigo pendiente
    si hay posición válida, agregar el enemigo y descontarlo de los pendientes
    reiniciar la espera de 2 segundos
  registrar las apariciones especiales para impedir duplicados

Mejores partidas
  copiar los registros leídos
  ordenar la copia por tiempo de supervivencia de mayor a menor
  conservar el orden de registro en los empates
  devolver la tabla ordenada

Estadísticas del jugador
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
| Mapa y cámara | Dimensiones, posición inicial, resolución y límites del encuadre. |
| Balance | Atributos iniciales del jugador y enemigos, proyectiles e invulnerabilidad. |
| Apariciones | Intervalos, cantidades, posiciones, número de minijefes y momento del jefe final. |
| Resultado simultáneo | Prioridad cuando el jugador y el jefe final llegan a cero en una misma actualización. |
| Ajustes | Representación de su apertura y momento de guardado de cambios. |
| Configuración | Ruta, formato de archivo y volúmenes predeterminados. |
| Recursos | Dimensiones gráficas, animaciones, recursos imprescindibles y manejo de fallos de carga. |

Resolver una cuestión de esta tabla concreta la versión académica; no autoriza incorporar sistemas del diseño ampliado. Las modificaciones importantes se registrarán también en `Decisiones.md` cuando exista.
