# Mahou

Proyecto individual de SIS-112 Programación I: desarrollo de un videojuego de acción y supervivencia en dos dimensiones mediante programación modular en C++ y SFML.

El diseño académico propone controlar a una hechicera con vista superior, desplazarse por un mapa, disparar proyectiles hacia el cursor y enfrentar oleadas de enemigos hasta derrotar al jefe final.

**Autor:** Mathias Ignacio Ruiz Rodriguez.  
**Institución:** Universidad Católica Boliviana «San Pablo», Ingeniería de Sistemas.

## Estado del proyecto

El proyecto se encuentra en desarrollo. La descripción de este README corresponde al objetivo académico y no implica que todas las funciones estén implementadas.

El funcionamiento comprobado, los problemas conocidos y la próxima tarea se documentarán en `docs/Estado.md`.

## Alcance académico

- Una hechicera controlable y un mapa de arena.
- Movimiento mediante teclado, apuntado con ratón y ataque básico con proyectiles.
- Enemigos básicos, rápidos, tanques, minijefes y un jefe final.
- Colisiones, daño e invulnerabilidad temporal.
- Menú, ajustes de audio, pausa y resultados.
- Animaciones, música y efectos de sonido.
- Persistencia local de las preferencias de volumen.
- Módulo Historial previsto para guardar y leer partidas terminadas en binario y calcular las mejores partidas por tiempo y las estadísticas por jugador.

Las clases adicionales, ataques cargados, habilidades, experiencia, niveles, economía y equipamiento pertenecen al diseño ampliado. No forman parte del compromiso académico vigente.

## Entorno previsto

| Componente | Elección documentada |
| --- | --- |
| Sistema operativo objetivo | Windows 11 |
| Lenguaje | C++17 |
| Biblioteca multimedia | SFML 3.0.1 |
| Compilador | GCC / MinGW-w64 mediante MSYS2 UCRT64 |
| Compilación | CMake y Ninja |
| Editor utilizado | Visual Studio Code |
| Recursos gráficos | Aseprite |
| Control de versiones | Git |

Estos datos describen el entorno acordado. Las versiones efectivamente instaladas, rutas y preparación del equipo deben comprobarse en [Configuracion.md](docs/Configuracion.md) y en los archivos actuales de compilación. Visual Studio Code y Aseprite son herramientas de desarrollo; no se requieren para ejecutar una distribución preparada del juego.

## Compilar y ejecutar

Consultar [docs/Configuracion.md](docs/Configuracion.md), que contiene el entorno, las ubicaciones y el procedimiento de configuración, compilación y ejecución.

Los comandos rápidos se incorporarán aquí cuando se hayan revisado ese documento y los archivos actuales del proyecto. No se presupone todavía un nombre ni una ubicación del ejecutable. El procedimiento deberá indicar desde qué directorio ejecutarlo para que encuentre sus recursos.

## Controles previstos

| Acción | Entrada |
| --- | --- |
| Movimiento | W, A, S y D |
| Apuntado | Cursor del ratón |
| Ataque básico | Botón izquierdo |
| Pausa y reanudación | Esc durante la partida |
| Interacción con menús | Ratón |

Esta tabla describe los controles del diseño vigente. Su disponibilidad debe confirmarse en el estado de implementación. La modalidad de disparo por pulsación o por mantenimiento del botón sigue pendiente de decisión.

## Organización

| Ubicación | Contenido |
| --- | --- |
| `src/` | Código fuente y módulos del juego. |
| `assets/` | Recursos cargados en ejecución: imágenes, fuentes y audio. |
| `art-source/` | Originales editables de recursos gráficos. |
| `docs/` | Configuración, diseño, perfil y seguimiento. |
| `build/` | Archivos generados de compilación, excluidos de Git. |
| `CMakeLists.txt` | Definición de compilación y dependencias. |
| `AGENTS.md` | Instrucciones para asistentes que trabajen en el proyecto. |

La tabla representa la organización acordada; debe contrastarse con la carpeta real al integrar esta documentación.

## Documentación

- [Configuración del entorno y ejecución](docs/Configuracion.md).
- [Diseño de la versión académica](docs/Diseno.md).
- [Observaciones de la revisión del perfil](docs/OBSERVACIONES_Perfil_Ruiz.docx).
- [Instrucciones de trabajo para asistentes](AGENTS.md).
- Perfil académico simplificado: documento enviado al docente, conservado en `docs/` con su nombre real.

Documentos previstos: `docs/Referencias/Diseno_Ampliado.md`. Se añadirán enlaces cuando existan. El perfil ampliado debe identificarse como borrador de referencia futura y mantenerse separado del perfil académico.

## Recursos y créditos

- Roboto, © 2011 The Roboto Project Authors. Licencia SIL Open Font License 1.1. [Fuente incluida](assets/fonts/Roboto.ttf) · [Licencia](assets/fonts/OFL.txt)

Los recursos gráficos, fuentes, música y sonidos externos deberán registrar su autor, procedencia, licencia y atribución cuando se incorporen. Todavía no se declara una licencia general del proyecto ni un inventario de recursos externos verificado.
