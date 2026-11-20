# Mahou — Estado del proyecto

## Base de este registro

Durante esta revisión se leyó ese documento, pero no se inspeccionaron los archivos actuales de código ni se realizó una nueva compilación o ejecución. La fecha exacta de la ejecución descrita no consta en la fuente. No se ha asociado este estado a un commit de Git.

## Situación documentada

El programa abre una ventana titulada **Mahou** y dibuja un círculo rosa sobre un fondo morado oscuro.

| Elemento | Estado y evidencia |
| --- | --- |
| Apertura de ventana | Registrada por el desarrollador en la configuración. |
| Dibujo de una figura y fondo de prueba | Registrado por el desarrollador en la configuración. |
| Compilación actual | Pendiente de comprobar; existen comandos documentados. |
| Organización modular actual | Pendiente de revisar en el código. |
| Movimiento, apuntado y cámara | No acreditados por la fuente revisada. |
| Disparos, enemigos, oleadas y combate | No acreditados por la fuente revisada. |
| Menú, pausa, resultados y ajustes | No acreditados por la fuente revisada. |
| Animaciones, audio y persistencia | No acreditados por la fuente revisada. |

«No acreditado» significa que la documentación revisada no permite establecer si está implementado o funciona. No equivale a afirmar que esté ausente.

## Entorno y ejecución

La fuente documenta Windows 11, Visual Studio Code, GCC mediante MSYS2 UCRT64, CMake, Ninja y SFML 3.0.1. Identifica `X:\Proyectos\Mahou` como carpeta del proyecto.

Las rutas, requisitos y comandos se mantienen en `Configuracion.md`. Este archivo no los duplica para evitar que queden desactualizados entre documentos.

## Problemas conocidos

La fuente revisada no describe errores actuales. Esto no constituye una comprobación de ausencia de errores.

## Documentación preparada

- Perfil académico simplificado enviado al docente, según lo indicado por el estudiante.
- `Diseno.md`: comportamiento previsto de la versión académica.
- `AGENTS.md`: instrucciones de trabajo y verificación para asistentes.
- `README.md`: presentación y navegación del proyecto.
- `Decisiones.md`: acuerdos importantes y sus consecuencias.
- `Estado.md`: este registro inicial.

Los archivos se han preparado como entregables documentales. Su incorporación a la carpeta local del proyecto y su registro en Git deben comprobarse; no se dan por realizados en esta revisión.

## Próximo paso propuesto

Revisar el código fuente, `CMakeLists.txt` y los archivos de configuración de compilación presentes. Confirmar qué está implementado, compilar y ejecutar en el entorno del desarrollador, y actualizar este registro con la evidencia obtenida.

A partir de esa revisión se elegirá una primera tarea pequeña de implementación conforme al alcance académico vigente. No se establece todavía como hecho que falte una función concreta.

## Cómo actualizar este archivo

- Mantener una descripción breve del estado actual, sin convertir el archivo en una copia de las conversaciones.
- Para cada avance, distinguir código implementado, compilación correcta y comportamiento comprobado al ejecutar.
- Registrar fecha, entorno y commit cuando estén disponibles.
- Indicar quién realizó la comprobación cuando sea relevante y qué no pudo verificarse.
- Describir errores con pasos para reproducirlos y retirar los que se hayan resuelto, conservando su historial en Git.
- Actualizar la siguiente tarea cuando cambie la prioridad.
