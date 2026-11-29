# ADR-0007 — Siembra de datos de demostración

- **Estado:** supersedida por `ADR-0008` (2026-11-29)
- **Fecha:** 2026-11-29
- **Relacionada:** `ADR-0006` (fecha inicial de la siembra), `ADR-0001` (facturación)

## Contexto

La app arrancaba con repositorios vacíos: había que cargar clientes y cubículos a
mano antes de poder demostrar un alquiler. Al mismo tiempo, `logs/acciones.log`
guardaba eventos de sesiones anteriores que no tenían ningún objeto correspondiente
en la memoria de la sesión nueva, lo que hacía confusa la demostración.

## Decisión

- `seedDemoData(System&)` siembra al arrancar la app principal: tres clientes con
  canales WhatsApp/Facebook/Instagram, tres cubículos y un alquiler `PENDIENTE` con
  su factura.
- El alquiler se fecha con `desde = hoy + 2` y `hasta = hoy + 4`, donde `hoy` es la
  fecha del archivo compartido (`ADR-0006`). Así la siembra sigue siendo válida
  aunque la fecha simulada haya avanzado.
- La siembra llama a los servicios, no a los repositorios: respeta las validaciones
  y genera las mismas entradas de log que una operación humana.
- Los tests construyen su propio `System` con el constructor inyectado de `App` y no
  siembran; cada test controla sus datos.
- Los logs se abren en modo append (`idea.md`, `especificacion-funcional.md`): son un
  registro de uso. `make clean` los borra cuando se quiere una sesión limpia.

## Alternativas descartadas

**Arrancar vacío y cargar todo a mano.** Es lo que ocurría: la demo empieza con
demasiados pasos antes de ver una regla de negocio.

**Sembrar los repositorios directamente.** Saltaría las validaciones y no dejaría
constancia en los logs de por qué existen esos objetos.

**Persistir la siembra en disco.** La persistencia del dominio está fuera de alcance
(`idea.md`); los únicos archivos son el reloj y los logs.

## Consecuencias

- Cada arranque ofrece el mismo escenario inicial, relativo a la fecha simulada.
- Los eventos de la siembra aparecen en los logs, así que el historial explica el
  estado inicial de la sesión.
- Al reiniciar sin limpiar, los eventos de siembra se repiten en el log; eso es
  esperable en un log append y se resuelve con `make clean`.
- Si se agrega una persistencia real, la siembra debe pasar a ser una migración o un
  comando explícito, no un efecto de arranque.
