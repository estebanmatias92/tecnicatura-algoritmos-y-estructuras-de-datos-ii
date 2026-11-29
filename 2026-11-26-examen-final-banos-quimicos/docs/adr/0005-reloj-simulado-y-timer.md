# ADR-0005 — Reloj simulado y timer por loop-check

- **Estado:** supersedida por `ADR-0006` (2026-11-29)
- **Fecha:** 2026-11-28
- **Relacionada:** `ADR-0001` (avisos), `ADR-0002` (disponibilidad)

## Contexto

El dominio no puede leer el reloj del sistema: las reglas de vencimiento, entrega y
retiro deben poder probarse en minutos. El brief propone un `Clock` inyectado y un
`scheduler` que avanza el tiempo; también sugiere un timer de 1 segundo = 1 día. Un
timer con hilo propio agrega sincronización y tests inestables. El avance manual
desde el menú era otra opción, pero deja la demo en dos caminos distintos y permite
saltos que cruzan recordatorios.

## Decisión

- El dominio depende de `Clock.today()`; la demo usa `SimulatedClock`, con una
  fecha propia que solo el `Scheduler` modifica.
- El `Scheduler` avanza **un día por tick** y dispara la reconciliación del
  servicio. Es el único camino por el que el tiempo se mueve.
- El timer es **loop-check**: en cada iteración del menú se consulta un reloj
  monotónico, se acumulan los milisegundos y se aplican los días completos
  transcurridos (1 segundo real = 1 día simulado). No usa hilos.
- El timer es **opt-in**: se activa y desactiva desde el submenú Tiempo. No hay
  opción de avance manual.
- El avance es día a día, no un salto: así ningún recordatorio de entrega o retiro
  se pierde entre dos fechas.
- Los tests inyectan un `Clock` fijo o un `SimulatedClock` y llaman al `Scheduler`
  con milisegundos controlados; nunca duermen.

## Alternativas descartadas

**Leer la fecha del sistema operativo.** Descartada: hace imposible la demo y los
tests deterministas.

**Timer con hilo en segundo plano.** Descartado: avanza mientras el menú espera
entrada, pero exige sincronizar reloj, servicio y repositorios, y vuelve frágiles
los tests.

**Avance manual desde el menú.** Descartado: duplica los caminos de avance y permite
saltos que cruzan un recordatorio. El timer cubre la demo y el test controla el
reloj directamente.

**Saltar varios días de una vez.** Descartado: puede cruzar un recordatorio y
omitirlo; el avance día a día mantiene la semántica de los avisos.

## Consecuencias

- Los tests inyectan un `Clock` fijo o un `SimulatedClock` y controlan el tiempo sin
  dormir; el `Scheduler` recibe milisegundos y aplica los días completos.
- El timer solo avanza cuando el menú itera; si el operador deja la app idle, el
  tiempo no corre. Es una limitación aceptada del alcance.
- La demo exige activar el timer para ver transiciones; el submenú Tiempo muestra su
  estado.
- Un timer con hilo futuro puede implementar el mismo `Scheduler` sin tocar el
  dominio.
