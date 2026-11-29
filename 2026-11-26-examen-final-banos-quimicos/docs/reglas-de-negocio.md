# Reglas de Negocio — Examen Final 2026-11-26 (Alquiler de cubículos químicos)

> Reglas que el dominio impone por sí mismo, independientes de la interfaz y del
> almacenamiento. Cada regla traza a `registro-necesidades.md` (`RN-###`) y se
> verifica en `criterios-de-aceptacion.md` (`AC-###`).
>
> Una regla de negocio no es un requisito funcional: el requisito pide *qué* debe
> poder hacer el sistema; la regla fija *qué no puede ser verdad* en ningún estado
> del sistema. La columna **Se hace cumplir en** indica dónde se vuelve imposible
> violarla, para que la regla no dependa de que cada punto de uso se acuerde de
> validarla.

## Catálogo de reglas

| ID | Regla | Tipo | Origen | Se hace cumplir en |
|----|-------|------|--------|--------------------|
| BR-001 | El nombre de un `Client` no es vacío. | Invariante | RN-001 | `Client` (constructor) |
| BR-002 | Un `Contact` tiene un canal válido y un dato válido para ese canal: WhatsApp exige entre 8 y 15 dígitos; Facebook e Instagram exigen entre 1 y 30 caracteres alfanuméricos, `.` o `_`. | Invariante | RN-001 | `Contact` (constructor) |
| BR-003 | El código de un `PortableRestroom` no es vacío y es único entre los cubículos no dados de baja. | Invariante | RN-002 | `PortableRestroom` + `RestroomRepository` |
| BR-004 | La `dailyRate` de un `PortableRestroom` es mayor que cero. | Invariante | RN-002 | `Money` + `PortableRestroom` |
| BR-005 | Un `Rental` tiene al menos un `PortableRestroom` y no repite ninguno. | Invariante | RN-003 | `Rental` (constructor) |
| BR-006 | Todos los cubículos de un `Rental` están `DISPONIBLE` al crear el alquiler; el alta los pasa a `RESERVADO` de forma atómica. | Invariante | RN-003 | `Rental` + `RentalService` |
| BR-007 | En el alta, `desde >= hoy` y `desde - hoy <= 5`: la ventana pendiente es de hasta 5 días. | Invariante | RN-003 | `Rental` (constructor con `today`) |
| BR-008 | En el alta, `desde < hasta` y `hasta - desde + 1 <= 30`: el período vigente es de hasta 30 días inclusivos. | Invariante | RN-003 | `Rental` (constructor) |
| BR-009 | La dirección de entrega (`address`) no es vacía. | Invariante | RN-003 | `Rental` |
| BR-010 | El estado de un cubículo es exactamente `DISPONIBLE` o `RESERVADO`; solo el `Rental` lo cambia con `reserve()`/`release()`. | Invariante | RN-003 | `PortableRestroom` (mutadores privados) + `Rental` |
| BR-011 | Un alquiler `PENDIENTE` o `VIGENTE` compromete sus cubículos durante toda su vida, sin importar las fechas del período. | Invariante | RN-003 | `Rental` |
| BR-012 | Un alquiler terminal (`VENCIDO` o `CANCELADO`) libera sus cubículos exactamente una vez. | Invariante | RN-005, RN-011 | `Rental` (transiciones) |
| BR-013 | Todo `Rental` tiene exactamente una `Invoice`, con número único autogenerado, `PAID`, emitida al crear. | Invariante | RN-006 | `InvoiceService` + `InvoiceRepository` |
| BR-014 | El total de la factura es `Σ(dailyRate × (hasta - desde + 1))`; los días pendientes no se facturan. | Derivada | RN-006 | `InvoiceService` |
| BR-015 | Los términos financieros de una `Invoice` quedan congelados: no se editan período, cubículos ni total; solo cambia `PAID → REFUNDED`. | Invariante | RN-006 | `Invoice` (sin setters) |
| BR-016 | Una cancelación con `hoy < desde` reintegra la factura; con `hoy >= desde` no hay reintegro, aunque los cubículos se liberen. | Regla de decisión | RN-005 | `RentalService` + `InvoiceService` |
| BR-017 | Un `Rental` activo solo admite edición de `address`. | Prohibición | RN-019 | `Rental` + `RentalService` |
| BR-018 | No se da de baja un `Client` con alquileres `PENDIENTE` o `VIGENTE`. | Prohibición | RN-001, RN-020 | `ClientService` |
| BR-019 | No se da de baja un `PortableRestroom` que esté `RESERVADO`. | Prohibición | RN-002, RN-020 | `RestroomService` |
| BR-020 | Las bajas son lógicas: la entidad se marca y sigue siendo visible en el historial de alquileres terminales. | Invariante | RN-020 | Repositorios en memoria |
| BR-021 | Cada `NotificationEvent` se envía como máximo una vez por `Rental`. | Invariante | RN-008 a RN-012 | `Rental::notify()` + `sentEvents` |
| BR-022 | El tick es idempotente: los alquileres terminales se omiten y repetir el tick no repite transiciones ni avisos. | Invariante | RN-018 | `RentalService::tick()` |
| BR-023 | El alta de un `Rental` es atómica: si falla cualquier validación, no queda alquiler ni factura ni cubículo reservado. | Invariante | RN-003, RN-006 | `RentalService::create()` |
| BR-024 | Cambiar la `dailyRate` de un cubículo no modifica facturas ya emitidas. | Invariante | RN-002, RN-006 | `Invoice` (total almacenado) |
| BR-025 | Un `Rental` con `desde == hoy` nace `VIGENTE`; uno con `desde > hoy` nace `PENDIENTE`. | Derivada | RN-003, RN-018 | `Rental` (constructor) |
| BR-026 | La cancelación solo vale desde `PENDIENTE` o `VIGENTE`; `VENCIDO` y `CANCELADO` son terminales. | Invariante | RN-005 | `Rental::cancel()` |
| BR-027 | Un aviso de entrega o retiro se envía el día anterior exacto (`hoy == desde - 1` / `hoy == hasta - 1`), nunca antes ni después. | Derivada | RN-009, RN-010 | `Rental::tick()` |

## Detalle de las reglas no obvias

### BR-002 — El contacto como par canal/dato

El canal y el dato viven en el mismo value object. Un `Contact` de WhatsApp con un
nombre de usuario de Facebook sería un estado representable si fueran dos campos
sueltos; acá el constructor valida el dato contra el canal y lo vuelve imposible.
La validación es deliberadamente laxa (formato, no existencia real): los canales son
mocks y no hay integración.

### BR-003 — Unicidad del código de cubículo

La unicidad no puede vivir en `PortableRestroom`: dos objetos distintos con el mismo
`code` serían válidos por separado. Vive en el repositorio, que conoce el conjunto.
El constructor solo garantiza que el código no sea vacío. Un cubículo dado de baja
no bloquea reutilizar su código, porque ya no participa de altas nuevas.

### BR-006 / BR-010 / BR-011 — La reserva es binaria y atómica

Al crear el alquiler se verifica que **todos** los cubículos estén `DISPONIBLE` y
recién entonces se reservan todos. Si uno falla, no se reserva ninguno: el servicio
construye el `Rental` (que valida y reserva) antes de guardarlo. La disponibilidad no
mira fechas: un alquiler activo compromete el cubículo aunque su período sea futuro
o no se solape con otro. Es una limitación deliberada del alcance (ADR-0002).

### BR-013 / BR-014 — Factura 1:1 y total derivado al emitir

La factura se emite una sola vez, dentro del alta, después de que el `Rental` quedó
válido. El total se calcula en ese momento y se **almacena** en la factura: no se
recalcula al mostrarla. Guardarlo es lo que congela el precio (BR-024) y evita que
un cambio de tarifa altere facturas viejas. El número `F-0001` lo asigna el
repositorio y nunca se reutiliza.

### BR-016 — Reintegro solo antes de la entrega

Si el alquiler todavía no empezó (`hoy < desde`), el servicio no prestó nada y
corresponde reintegrar el total. Si ya empezó, el cubículo estuvo comprometido y no
hay reintegro; la cancelación igual libera los cubículos y avisa. No hay reintegros
proporcionales ni notas de crédito: es alcance explícitamente fuera del examen.

### BR-021 / BR-027 — Avisos exactos y una sola vez

`sentEvents` es un `std::set<NotificationEvent>` por alquiler. Cada aviso se compone
y se envía solo si su evento no está en el conjunto; después se inserta. Los avisos
de entrega y retiro se disparan en el tick comparando la fecha exacta, no con `<=`:
si el operador salta días, el aviso no se envía tarde. Por eso el `Scheduler` avanza
día a día (ADR-0005).

### BR-023 — Atomicidad del alta

El orden es: validar cliente y cubículos → construir `Rental` (valida fechas, topes,
dirección, duplicados y disponibilidad; reserva) → guardar alquiler → emitir factura
→ enviar aviso de factura. Si algo falla antes de guardar, no hay efecto. Si fallara
la emisión de la factura (no ocurre en memoria), el alquiler ya reservó cubículos;
por eso la emisión se hace inmediatamente después y sin validaciones que puedan
fallar.

### BR-024 — Tarifa histórica

La factura guarda el total, no la tarifa. Cambiar `dailyRate` en el catálogo afecta
solo facturas futuras. No hay catálogo de precios históricos: es una consecuencia
aceptada de almacenar el total y no la tarifa.
