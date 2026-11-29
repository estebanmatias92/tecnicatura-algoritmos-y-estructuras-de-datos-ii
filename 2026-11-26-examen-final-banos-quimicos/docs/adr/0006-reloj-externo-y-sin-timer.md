# ADR-0006 — Reloj externo por archivo, sin timer en el menú

- **Estado:** aceptada — reemplaza `ADR-0005`
- **Fecha:** 2026-11-29
- **Relacionada:** `ADR-0005` (supersedida), `ADR-0004` (errores), `ADR-0008` (siembra)

## Contexto

`ADR-0005` fijó un timer *loop-check* de 1 segundo real = 1 día simulado, activado
desde un submenú Tiempo. En la práctica el timer resulta demasiado rápido para
seguir una demostración, y el hecho de gestionar el tiempo dentro del menú de
alquileres mezcla dos responsabilidades: operar alquileres y controlar el reloj.
Además, un timer que solo avanza cuando el menú itera no sirve para manipular el
tiempo desde otro proceso.

La consigna exige que el dominio reciba `Clock.today()` inyectado y que el menú no
decida qué fecha es "hoy". Eso permite mover el control del tiempo fuera del proceso
de la app sin tocar el dominio.

## Decisión

- La fecha simulada vive en `runtime/fecha.txt` (`YYYY-MM-DD`), un archivo de estado
  de ejecución, no persistencia del dominio.
- El adaptador `FileDate` implementa `DateSource` y `Clock` indirectamente: lee el
  archivo y lo crea con la fecha del sistema si no existe. El dominio sigue viendo
  solo `Clock.today()`.
- Un segundo ejecutable, `qbgotec-clock`, es la única herramienta para cambiar la
  fecha: `show`, `advance N` y `set YYYY-MM-DD`. El avance es **solo hacia adelante**;
  un `set` hacia atrás se rechaza. `make clean` borra el archivo y reinicia la demo.
- La app consulta `DateSource` en cada iteración del menú. `Scheduler::advanceTo(Date)`
  aplica **un día por vez** y llama a `RentalService::tick()` en cada día; por eso un
  salto de varios días no pierde recordatorios. Cada día imprime `MSG-018`.
- Se eliminan el submenú Tiempo, `Scheduler::update(millis)`, el reloj monotónico y
  los mensajes `MSG-013`…`MSG-017`.
- Los tests inyectan un `DateSource` falso y usan `SimulatedClock` con `Scheduler`;
  nunca duermen ni leen el archivo real salvo en el test unitario de `FileDate`.

## Alternativas descartadas

**Bajar el timer a 5 segundos por día.** Resuelve la velocidad pero mantiene el
control del tiempo dentro del menú de alquileres y no permite manejarlo desde otra
terminal.

**Timer con hilo propio.** Avanza mientras el menú espera entrada, pero exige
sincronizar reloj, repositorios y servicios entre hilos; vuelve frágiles los tests y
no aporta nada a la demostración.

**Avance manual dentro del menú de alquileres.** Duplica los caminos de avance y
vuelve a mezclar la gestión del tiempo con la operación comercial.

## Consecuencias

- Hay dos procesos: la app de alquileres y la CLI del reloj. Se coordinan por un
  archivo compartido; la app percibe el cambio recién en la próxima iteración del
  menú. Sin hilos, esa es la limitación aceptada.
- `runtime/fecha.txt` y `logs/` están en `.gitignore`; `make clean` borra ambos.
- Los logs siguen en modo append: son el historial de uso, no un estado que deba
  coincidir con la memoria de una sesión nueva.
- Un futuro adaptador (por ejemplo un reloj remoto) solo debe implementar
  `DateSource`; el dominio y los servicios no cambian.
