# Mahou — Registro de decisiones

Este archivo conserva los acuerdos importantes del proyecto, sus motivos y sus consecuencias. Describe decisiones de trabajo y diseño; no certifica que estén implementadas.

El comportamiento previsto se desarrolla en `Diseno.md`; el avance comprobado corresponde a `Estado.md`; el entorno y los comandos corresponden a `Configuracion.md`.

## Mantenimiento del registro

- Añadir una entrada cuando se acuerde un cambio relevante de alcance, arquitectura o funcionamiento.
- Usar identificadores consecutivos y estados: vigente, sustituida o descartada.
- Si una decisión cambia, conservar la entrada anterior, actualizar su estado y enlazar la nueva decisión que la sustituye.
- No registrar propuestas pendientes como acuerdos vigentes ni documentar aquí cada corrección menor.
- Registrar la fecha de los acuerdos futuros cuando se conozca; no reconstruir fechas sin evidencia.
- Las instrucciones actuales del usuario pueden modificar estos acuerdos. Actualizar entonces los documentos afectados.

Las entradas iniciales consolidan los acuerdos establecidos durante la preparación de la documentación.

## D-001 — Priorizar la versión académica

**Estado:** sustituida por D-011.

**Decisión:** completar primero la versión académica descrita en el perfil simplificado enviado al docente. Las ampliaciones se incorporarán mediante tareas que las incluyan expresamente.

**Motivo:** disponer de una entrega completa y verificable antes de aumentar el alcance.

**Consecuencia:** la primera versión comprende una hechicera, un mapa, movimiento y apuntado, proyectiles básicos, enemigos y oleadas, minijefes y jefe final, daño e invulnerabilidad, menú, ajustes, pausa y resultados, con recursos gráficos y sonoros. Las características ampliadas no son requisitos actuales.

## D-002 — Separar el diseño vigente del ampliado

**Estado:** vigente. D-011 actualiza la referencia académica.

**Decisión:** `Diseno.md` describe la versión académica y `Diseno_Ampliado.md` conserva las propuestas futuras. El perfil académico vigente se identifica en D-011 y el perfil ampliado se conserva como borrador.

**Motivo:** evitar que los documentos históricos o las ideas futuras se interpreten como instrucciones actuales de implementación.

**Consecuencia:** selección de clases, Aventurera, ataques cargados, habilidades, experiencia, niveles, dinero, cofres, compras, inventario, pasivos y amuletos quedan fuera del alcance académico. Su presencia en un documento anterior no autoriza incorporarlos a una tarea actual.

## D-003 — Mantener una sola base de código

**Estado:** vigente.

**Decisión:** desarrollar la versión académica y las posteriores ampliaciones sobre un único proyecto Mahou versionado con Git, sin mantener dos carpetas independientes de código por alcance.

**Motivo:** evitar duplicar correcciones y mantener implementaciones divergentes.

**Consecuencia:** cuando se complete una entrega estable, se podrá identificar ese estado mediante una etiqueta o referencia de Git y continuar el desarrollo desde una base recuperable. Esta decisión no implica que ya exista esa etiqueta ni un repositorio remoto configurado.

## D-004 — Organizar la lógica con funciones y estructuras

**Estado:** vigente.

**Decisión:** utilizar C++17 y SFML 3, organizando la lógica propia mediante funciones y estructuras distribuidas en módulos de responsabilidad definida. Mantener `main()` como punto de entrada y delegar la coordinación según el diseño vigente.

**Motivo:** aplicar el enfoque modular del proyecto académico y facilitar que el estudiante comprenda y defienda el código.

**Consecuencia:** compartir estado mediante parámetros y resultados, evitar variables globales de estado y separar control, entrada, entidades y mapa, combate, presentación, recursos y audio, y configuración. Los tipos de SFML pueden utilizarse sin desarrollar una arquitectura propia basada en herencia.

## D-005 — Limitar la persistencia a las preferencias de audio

**Estado:** sustituida por D-008.

**Decisión:** guardar únicamente el volumen de música y el volumen de efectos en la versión académica.

**Motivo:** delimitar la persistencia comprometida y evitar añadir un sistema de guardado de sesiones.

**Consecuencia:** `Partida` se mantiene en memoria y se restablece al reiniciar. No se incluyen reanudación de partidas, historial de resultados ni bases de datos. El formato, la ubicación del archivo y los valores predeterminados se concretarán durante la implementación.

## D-006 — Separar simulación y presentación

**Estado:** vigente.

**Decisión:** mantener la actualización de reglas de juego separada del dibujo. Durante la pausa, detener la simulación y conservar la atención de eventos y la representación gráfica.

**Motivo:** permitir una pausa coherente y evitar que el dibujo altere el funcionamiento de la partida.

**Consecuencia:** el dibujo no modifica salud, apariciones ni resultado. Movimiento y temporizadores usan `deltaTime`, con un responsable de actualización por dato. Al reanudar no se aplica a la simulación todo el tiempo transcurrido durante la pausa.

## D-007 — Conservar documentación con responsabilidades distintas

**Estado:** vigente.

**Decisión:** mantener configuración, diseño, estado y decisiones en archivos separados; usar `README.md` como entrada al proyecto y `AGENTS.md` como instrucciones de trabajo para asistentes.

**Motivo:** permitir retomar el trabajo a partir de archivos vigentes sin depender del historial completo de conversaciones.

**Consecuencia:** los comandos se mantienen en `Configuracion.md`; las reglas previstas, en `Diseno.md`; el funcionamiento documentado y sus verificaciones, en `Estado.md`; los motivos de acuerdos importantes, aquí. El README no duplica el seguimiento detallado y el perfil enviado se conserva como referencia académica.

## D-008 — Incorporar el historial binario de partidas

**Estado:** vigente.

**Decisión:** guardar un registro por partida terminada y ofrecer dos cálculos en el menú principal. El módulo Historial concentra la lectura, la escritura y los cálculos. Control coordina el registro al finalizar y las consultas del menú. Presentación dibuja sus resultados. Las mejores partidas se ordenan por tiempo de supervivencia. Las estadísticas muestran partidas jugadas, porcentaje de victorias y tiempo promedio por jugador.

**Motivo:** atender las observaciones de la revisión 1 del perfil SIS-112. El alcance quedó recogido en los requerimientos 9 a 11 del perfil aprobado. [Perfil académico corregido](Perfil_Academico_Corregido.docx)

## D-009 — Independizar el modelo y la lógica de SFML

**Estado:** vigente. Precisa la decisión D-004.

**Decisión:** representar el estado con tipos de C++ y confinar SFML a entrada, presentación y audio. La lógica, el historial y los cálculos deben quedar listos en la semana 3. Los recursos multimedia se incorporan después.

## D-010 — Resolver la victoria antes del daño por contacto

**Estado:** vigente.

**Decisión:** cuando un proyectil derrota al jefe, Control fija la victoria y cierra la actualización antes de aplicar daño por contacto o generar otro enemigo.

## D-011 — Adoptar el perfil corregido aprobado

**Estado:** vigente. Sustituye D-001 y actualiza la referencia de D-002.

**Decisión:** usar el perfil corregido aprobado por el director como referencia de alcance, diseño modular, validación y cronograma. Conservar el perfil original como antecedente. [Perfil académico corregido](Perfil_Academico_Corregido.docx)

**Consecuencia:** el registro se confirma desde Resultados en `historial.dat`. Los volúmenes se guardan en un archivo separado, se validan de 0 a 100 y usan 70 por cada dato ausente o inválido. El cronograma sitúa las preferencias y las consultas del historial en la semana 3 y la producción multimedia en la semana 4.

## D-012 — Guardar el volumen al ajustar cada barra

El 11 de diciembre de 2026 se concretó el formato previsto en D-011. Cada clic guarda los dos volúmenes como enteros binarios de 32 bits en `configuracion.dat`, reemplazando el archivo mediante una escritura temporal. Ajustes aplica el cambio en el momento e informa si el guardado falla.

## D-013 — Conservar un disparo por clic para la entrega

**Estado:** vigente.

El 14 de diciembre de 2026 se decidió entregar el disparo básico con un proyectil por clic y sin intervalo adicional. El requisito funcional 5 del perfil aprobado conserva la redacción original sobre el intervalo.

## Cuestiones todavía abiertas

Quedan por concretar el balance de apariciones y el mínimo de opciones del menú principal. [Decisiones pendientes del diseño](diseno.md#14-decisiones-pendientes)
