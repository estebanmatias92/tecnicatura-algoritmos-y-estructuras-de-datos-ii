# ADR-0001 — Alcance ampliado: facturación, avisos de entrega y retiro

- **Estado:** aceptada
- **Fecha:** 2026-11-28
- **Relacionada:** `ADR-0002` (disponibilidad), `ADR-0003` (avisos)

## Contexto

`docs/idea.md` nació con un alcance acotado: avisos al vencer y al cancelar, sin
precios ni logística. Durante el grilling apareció un requisito emergente: facturar
al crear el alquiler, cobrar el período completo por adelantado y avisar también la
entrega y el retiro del cubículo. Eso agrega dinero, dirección de entrega y dos
eventos operativos que el enunciado original no menciona.

## Decisión

Se amplía el alcance del examen para incluir:

- **`Invoice`** 1:1 con el `Rental`, numerada automáticamente y `PAID` al crear. El
  total es `Σ(dailyRate × días del período vigente)`, con días inclusivos
  (`hasta - desde + 1`); los días pendientes no se facturan.
- **Cinco avisos**: `InvoiceNotice` al crear, `DeliveryReminder` el día anterior a
  `desde`, `PickupReminder` el día anterior a `hasta`, `ExpiryNotice` cuando
  `hoy > hasta` y `CancellationNotice` al cancelar.
- **Dirección de entrega obligatoria** (`address`, texto libre) en el `Rental`.
- **Términos financieros congelados** por la factura: no se editan período ni
  conjunto de cubículos después de crear el alquiler. Solo quedan la edición de
  `address`/contacto y la cancelación.
- **Reintegro total** si se cancela antes de `desde`; después de `desde` no hay
  reintegro, aunque los cubículos se liberan.

## Alternativas descartadas

**Mantener el alcance del brief** (solo vencimiento y cancelación). Descartada: el
requisito de facturación y logística ya fue aceptado como parte del trabajo.

**Facturación como contexto separado** (servicio o base aparte). Descartada: el
examen es una app de consola en memoria; un `InvoiceService` en el mismo proceso
alcanza y mantiene el alcance verificable.

**Facturas de ajuste o notas de crédito** ante ediciones. Descartadas: congelar los
términos financieros elimina la necesidad de un subsistema de ajustes.

**Sin reintegro** al cancelar. Descartada: una cancelación antes de que el servicio
se preste dejaría un cobro sin contraprestación.

## Consecuencias

- Aparecen `Invoice`, `Money`, `DailyRate`, `InvoiceService` y el estado
  `REFUNDED`; el alcance crece respecto del PDF original.
- El `Rental` deja de tener CRUD completo: su update se reduce a datos no
  financieros.
- Los tests deben cubrir total, estados de factura, reintegro y los cinco avisos.
- La defensa del examen debe explicar por qué el alcance se amplió y qué quedó
  fuera (por ejemplo, facturas de ajuste y devoluciones proporcionales).
