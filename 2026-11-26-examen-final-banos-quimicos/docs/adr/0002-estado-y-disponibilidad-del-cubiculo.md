# ADR-0002 — Estado del cubículo almacenado y disponibilidad binaria

- **Estado:** aceptada
- **Fecha:** 2026-11-28
- **Relacionada:** `ADR-0001` (alcance), `ADR-0006` (tiempo)

## Contexto

`docs/idea.md` dice que el estado del cubículo "se deriva de los alquileres", pero
también le asigna transiciones `reservar`/`liberar` y una FSM
`DISPONIBLE ↔ RESERVADO`. Son dos modelos distintos: un campo que se muta o una
consulta que se calcula. Además, la disponibilidad podía ser binaria (un alquiler
activo reserva el cubículo, sin importar fechas) o por período (solo los solapes
conflictúan).

## Decisión

- El `PortableRestroom` guarda su estado (`DISPONIBLE`/`RESERVADO`); solo el
  `Rental` lo cambia con `reservar()`/`liberar()`, y el servicio valida antes de
  llamar. La invariante "no puede estar disponible y reservado a la vez" vive en un
  solo lugar.
- La disponibilidad es **binaria**: cualquier alquiler `PENDIENTE` o `VIGENTE`
  compromete el cubículo, sin importar la fecha del período. No hay agenda por
  rango.
- Topes de duración: la ventana pendiente es de hasta 5 días antes de `desde`
  (`0 <= desde - hoy <= 5`); la ventana vigente es de hasta 30 días inclusivos
  (`hasta - desde + 1 <= 30`). Ambos se validan al crear; no se revalidan en cada
  tick.
- Entrega y retiro son avisos, no estados nuevos: el cubículo sigue `RESERVADO`
  hasta `VENCIDO` o `CANCELADO`.

## Alternativas descartadas

**Estado derivado por consulta.** Descartada: cada chequeo de disponibilidad
recorrería los alquileres y la invariante quedaría repartida entre consultas.

**Disponibilidad por período.** Descartada para este alcance: permite reservas
futuras no solapadas, pero exige una agenda, reglas de solape y una FSM distinta.
Queda como extensión futura.

**Estados físicos `EN_USO`/`EN_RETIRO`.** Descartados: la logística se representa
con avisos; agregar estados físicos duplicaría información que el alquiler ya
cuenta.

## Consecuencias

- Un segundo alquiler que pida un cubículo reservado se rechaza aunque los períodos
  no se solapen; es una limitación deliberada del alcance.
- El estado se puede reconstruir desde los alquileres si hiciera falta, pero la
  fuente de verdad es el campo.
- Los topes de duración se validan una sola vez, al crear, porque los términos
  financieros quedan congelados (`ADR-0001`).
- Migrar a disponibilidad por período requeriría reemplazar la FSM del cubículo y
  la regla de solape; por eso queda registrado como decisión, no como detalle.
