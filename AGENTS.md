# Instrucciones de trabajo — Mahou

## Contexto y objetivo

Mahou es un proyecto individual académico de SIS-112 Programación I. Es un videojuego de supervivencia 2D desarrollado en C++17 con SFML 3, para Windows 11.

El estudiante debe comprender, explicar y modificar el código durante la defensa. Las soluciones deben ser claras, proporcionadas al proyecto y acompañadas de explicaciones comprensibles. Utilizar funciones y estructuras de datos para la lógica propia y separar las responsabilidades en módulos.

## Alcance activo

Completar primero la versión académica: una hechicera, un mapa, movimiento WASD, apuntado con ratón, proyectiles básicos, enemigos y oleadas, minijefes, jefe final, colisiones, daño, invulnerabilidad temporal, menú, ajustes de audio, pausa y resultados.

No incorporar selección de clases, ataques cargados, habilidades especiales, experiencia, niveles, dinero, cofres, inventario, compras, pasivos o amuletos salvo que la tarea actual incluya expresamente esas ampliaciones. No preparar estructuras o sistemas completos para funciones futuras por anticipación.

Las instrucciones actuales del usuario tienen prioridad. Una ampliación expresamente solicitada no requiere una segunda confirmación por este archivo; debe reflejarse en la documentación cuando corresponda.

## Lectura y fuentes de referencia

Antes de modificar el código, revisar su estado actual y los documentos pertinentes:

| Documento | Función |
| --- | --- |
| `README.md` | Entrada al proyecto y navegación. |
| `docs/Diseno.md` | Comportamiento previsto de la versión académica. |
| `docs/Configuracion.md` | Entorno, ubicaciones y comandos de compilación y ejecución. |
| `docs/Estado.md`, si existe | Funcionamiento comprobado, limitaciones y siguiente tarea. |
| `docs/Decisiones.md`, si existe | Decisiones vigentes y acuerdos sustituidos. |
| `docs/Perfil_Academico_Corregido.docx` | Referencia vigente aprobada por el director. |

Consultar `Diseno_Ampliado.md`, el perfil ampliado y los documentos históricos solo cuando sean pertinentes. No tratarlos como requisitos actuales.

Si falta un documento, indicarlo sin inventar su contenido. Si hay contradicciones relevantes, señalarlas y resolver lo que permita la tarea actual; preguntar únicamente cuando la discrepancia impida decidir correctamente. No asumir que una función funciona porque exista código o porque aparezca en el diseño.

## Organización técnica

- Mantener `main()` como punto de entrada y delegar la coordinación a `ejecutarJuego()` según el diseño vigente.
- Separar control, entrada, entidades y mapa, combate, presentación, recursos y audio, y configuración.
- Compartir datos mediante parámetros y resultados; evitar variables globales de estado.
- Mantener separadas la actualización lógica y el dibujo. Dibujar no debe modificar salud, apariciones ni resultado.
- Usar `deltaTime` para movimiento y temporizadores; cada temporizador debe actualizarse en un único lugar.
- Respetar la pausa: congelar la simulación y mantener operativa la interfaz.
- Conservar los recursos mientras los objetos gráficos o sonoros los utilicen.
- La persistencia académica abarca preferencias de audio y el historial binario de partidas terminadas. El menú permite consultar mejores partidas y estadísticas.
- Mantener el modelo y la lógica del juego independientes de SFML. Usar tipos propios de C++ para posiciones y velocidades y reservar las llamadas a SFML para entrada, presentación y audio.
- Trabajar con la versión de SFML configurada en el proyecto. No copiar interfaces de SFML 2 sin comprobar su compatibilidad con SFML 3.

## Convenciones y mantenimiento

Leer primero las convenciones del código existente y mantenerlas. En código nuevo, usar identificadores descriptivos en español, sin tildes ni caracteres especiales, coherentes con `Jugador`, `Partida`, `vidaActual` y `ejecutarJuego()`. Conservar los nombres exigidos por bibliotecas y herramientas.

Usar comentarios para explicar decisiones, restricciones o motivos que no resulten claros al leer el código. Evitar comentarios que repitan cada instrucción y abstracciones que compliquen una tarea sencilla.

Mantener los cambios centrados en el objetivo solicitado. No renombrar o reorganizar todo el proyecto como efecto secundario. Añadir dependencias o cambiar la arquitectura solo cuando exista una necesidad concreta, explicando su consecuencia.

Los recursos de ejecución pertenecen a `assets/`; sus originales editables, a `art-source/`. Evitar rutas personales absolutas en el comportamiento distribuido del juego. No incluir archivos generados de `build/` en el control de versiones.

## Forma de trabajar y verificar

1. Revisar los archivos actuales y el estado de Git, si el proyecto está versionado. Preservar cambios del usuario ajenos a la tarea.
2. Identificar el comportamiento solicitado y realizar un cambio acotado que pueda comprobarse.
3. Obtener los comandos reales de `docs/Configuracion.md`, `CMakeLists.txt`, presets o scripts existentes. No inventar rutas, nombres de ejecutables ni comandos presentados como verificados.
4. Compilar con las herramientas disponibles y realizar las comprobaciones pertinentes. Si el entorno no permite compilar o ejecutar Windows/SFML, indicarlo y dar pasos concretos para la comprobación local.
5. Verificar visualmente cuando la tarea dependa de cámara, animaciones, interfaz o respuesta del combate. La compilación por sí sola no acredita esos comportamientos.
6. Añadir pruebas automatizadas cuando ayuden a comprobar reglas relevantes; evitar infraestructura desproporcionada para cambios pequeños.
7. Actualizar la documentación afectada y comunicar el resultado y las limitaciones de verificación.

No afirmar que una prueba pasó si no se ejecutó. Distinguir entre revisión del código, compilación, ejecución y comprobación visual. Cuando una decisión de diseño siga abierta, no presentarla como un acuerdo previo; concretarla según el contexto o solicitar la información necesaria si afecta materialmente a la experiencia.

## Documentación y comunicación

- Actualizar `docs/Estado.md`, si existe, cuando cambie el funcionamiento comprobado o aparezca un problema relevante. Indicar qué se verificó y en qué entorno.
- Actualizar `docs/Diseno.md` cuando se acuerde un cambio de comportamiento de la versión vigente.
- Registrar decisiones importantes en `docs/Decisiones.md`, si existe, señalando qué acuerdo sustituyen.
- Conservar el perfil corregido aprobado como referencia académica y el perfil original como antecedente. Actualizar la documentación de trabajo cuando cambie el código.
- No copiar conversaciones enteras en la documentación ni duplicar el estado detallado en el README.
- Explicar en español qué cambió, por qué, cómo funciona y cómo se comprobó. Referenciar los archivos pertinentes y facilitar la comprensión necesaria para la defensa.
