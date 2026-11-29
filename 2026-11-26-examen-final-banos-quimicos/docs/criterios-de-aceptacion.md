# Criterios de Aceptación — Examen Final 2026-11-26 (Alquiler de cubículos químicos)

> Un bloque por requisito funcional de `registro-necesidades.md`. Cada bloque nombra
> el `RN-###` que verifica y las `BR-###` que lo respaldan, de modo que la referencia
> funcione en los dos sentidos: del requisito a su aceptación y de la aceptación al
> requisito y a la regla.
>
> Formato: **Dado** (estado inicial) — **Cuando** (acción) — **Entonces** (resultado
> observable). Son la especificación de la que salen los tests; ningún criterio
> menciona clases ni funciones concretas. Los textos exactos de salida y los códigos
> `MSG-###` viven en `especificacion-funcional.md`.

## RN-001 — CRUD de clientes

**AC-001** · Reglas: BR-001, BR-002

- **Dado** un catálogo sin el cliente `Acme`, **cuando** el operador lo da de alta con
  nombre `Acme`, canal `WhatsApp` y teléfono `+5491155550001`, **entonces** el cliente
  queda registrado con un identificador nuevo y aparece en el listado.
- **Dado** un nombre vacío o compuesto solo por espacios, **cuando** se intenta el
  alta, **entonces** se rechaza con `MSG-020` y no se crea el cliente.
- **Dado** un contacto de WhatsApp con menos de 8 dígitos o con letras, **cuando** se
  intenta el alta, **entonces** se rechaza con `MSG-021`.
- **Dado** un contacto de Facebook con un nombre de usuario vacío o con espacios,
  **cuando** se intenta el alta, **entonces** se rechaza con `MSG-021`.

**AC-002** · Reglas: BR-020

- **Dado** un catálogo con clientes activos y uno dado de baja, **cuando** se lista,
  **entonces** se muestran los activos con identificador, nombre y canal; el dado de
  baja no aparece en el listado de altas nuevas.

**AC-003** · Reglas: BR-001, BR-002

- **Dado** un cliente existente, **cuando** se edita su nombre y su contacto por
  valores válidos, **entonces** el listado refleja los datos nuevos.
- **Dado** un cliente existente, **cuando** se intenta editar con nombre vacío o
  contacto inválido, **entonces** se rechaza con `MSG-020` o `MSG-021` y el cliente
  conserva sus datos anteriores.

**AC-004** · Reglas: BR-018, BR-020

- **Dado** un cliente sin alquileres activos, **cuando** se da de baja, **entonces**
  queda marcado como dado de baja y deja de aparecer en las altas nuevas.
- **Dado** un cliente con un alquiler `PENDIENTE` o `VIGENTE`, **cuando** se intenta
  dar de baja, **entonces** se rechaza con `MSG-035` y el cliente sigue activo.

## RN-002 — CRUD de cubículos

**AC-005** · Reglas: BR-003, BR-004

- **Dado** un catálogo sin el código `QR-001`, **cuando** se da de alta con tarifa
  diaria `15000.00`, **entonces** queda registrado como `DISPONIBLE` con esa tarifa.
- **Dado** un código ya usado por un cubículo activo, **cuando** se intenta dar de
  alta otro con el mismo código, **entonces** se rechaza con `MSG-022`.
- **Dado** un código vacío o una tarifa `0` o negativa, **cuando** se intenta el alta,
  **entonces** se rechaza con `MSG-022` o `MSG-023` y no se crea el cubículo.

**AC-006** · Reglas: BR-010

- **Dado** un catálogo con cubículos `DISPONIBLE` y `RESERVADO`, **cuando** se lista,
  **entonces** cada línea muestra código, tarifa diaria y estado.

**AC-007** · Reglas: BR-003, BR-004, BR-024

- **Dado** un cubículo existente, **cuando** se edita su código o su tarifa por
  valores válidos, **entonces** el listado refleja los datos nuevos.
- **Dado** un cubículo con facturas ya emitidas, **cuando** se cambia su tarifa,
  **entonces** los totales de esas facturas no cambian.

**AC-008** · Reglas: BR-019, BR-020

- **Dado** un cubículo `DISPONIBLE`, **cuando** se da de baja, **entonces** queda
  marcado como dado de baja y no puede usarse en altas nuevas.
- **Dado** un cubículo `RESERVADO`, **cuando** se intenta dar de baja, **entonces** se
  rechaza con `MSG-036` y el cubículo sigue `RESERVADO`.

## RN-003 — Alta de alquiler

**AC-009** · Reglas: BR-005 a BR-009, BR-011, BR-025

- **Dado** un cliente activo, dos cubículos `DISPONIBLE`, `hoy = 2026-11-28` y un
  período `2026-12-01` a `2026-12-03` con dirección `Av. Siempre Viva 742`, **cuando**
  se crea el alquiler, **entonces** queda `PENDIENTE`, ambos cubículos quedan
  `RESERVADO` y se emite una factura `PAID`.
- **Dado** el mismo escenario con `desde = hoy`, **cuando** se crea el alquiler,
  **entonces** nace `VIGENTE`.
- **Dado** un cliente o un cubículo dado de baja, **cuando** se intenta usarlo en un
  alta, **entonces** se rechaza con `MSG-024` o `MSG-025`.

**AC-010** · Reglas: BR-007, BR-008

- **Dado** `hoy = 2026-11-28`, **cuando** se intenta un alquiler con `desde =
  2026-11-27`, **entonces** se rechaza con `MSG-030`.
- **Dado** `hoy = 2026-11-28`, **cuando** se intenta un alquiler con `desde =
  2026-12-04` (6 días de anticipación), **entonces** se rechaza con `MSG-031`.
- **Dado** un período con `desde = 2026-12-03` y `hasta = 2026-12-01`, **cuando** se
  intenta el alta, **entonces** se rechaza con `MSG-032`.
- **Dado** un período de 31 días inclusivos, **cuando** se intenta el alta, **entonces**
  se rechaza con `MSG-033`.
- **Dado** un período de exactamente 30 días inclusivos y `desde` dentro de la ventana
  pendiente, **cuando** se crea el alquiler, **entonces** se acepta.

**AC-011** · Reglas: BR-005, BR-006

- **Dado** un alta sin cubículos, **cuando** se intenta crear, **entonces** se rechaza
  con `MSG-027`.
- **Dado** un alta que repite un cubículo, **cuando** se intenta crear, **entonces** se
  rechaza con `MSG-028`.
- **Dado** un cubículo `RESERVADO` por otro alquiler activo, **cuando** se intenta
  incluirlo, **entonces** se rechaza con `MSG-029` y ningún cubículo del alta cambia
  de estado.

**AC-012** · Reglas: BR-009

- **Dado** una dirección vacía o solo con espacios, **cuando** se intenta el alta,
  **entonces** se rechaza con `MSG-034`.

**AC-013** · Reglas: BR-023

- **Dado** un alta que falla por cualquier validación, **cuando** termina el intento,
  **entonces** no existe alquiler nuevo, no existe factura nueva y los cubículos
  conservan su estado anterior.

## RN-004 — Listado de alquileres

**AC-014** · Reglas: BR-020

- **Dado** un alquiler activo, **cuando** se lista, **entonces** la salida muestra
  identificador, nombre del cliente, códigos de los cubículos, período, dirección,
  estado y número/estado/total de la factura.
- **Dado** un alquiler terminal cuyo cliente o cubículo fue dado de baja después,
  **cuando** se lista, **entonces** la línea sigue mostrando los datos históricos.

## RN-005 — Cancelación de alquiler

**AC-015** · Reglas: BR-012, BR-026

- **Dado** un alquiler `PENDIENTE`, **cuando** se cancela, **entonces** pasa a
  `CANCELADO`, sus cubículos vuelven a `DISPONIBLE` y se envía `CancellationNotice`.
- **Dado** un alquiler `VIGENTE`, **cuando** se cancela, **entonces** pasa a
  `CANCELADO`, libera sus cubículos y se envía `CancellationNotice`.

**AC-016** · Reglas: BR-026

- **Dado** un alquiler `VENCIDO` o `CANCELADO`, **cuando** se intenta cancelar,
  **entonces** se rechaza con `MSG-037` y el alquiler no cambia.

**AC-017** · Reglas: BR-016

- **Dado** un alquiler `PENDIENTE` con `hoy < desde`, **cuando** se cancela, **entonces**
  la factura pasa a `REFUNDED` y se registra el reintegro.
- **Dado** un alquiler `VIGENTE`, **cuando** se cancela, **entonces** la factura sigue
  `PAID` y no se registra reintegro.

## RN-006 — Emisión de factura

**AC-018** · Reglas: BR-013, BR-014

- **Dado** un alta de alquiler exitosa, **cuando** termina, **entonces** existe
  exactamente una factura asociada, con número único, estado `PAID` y fecha de
  emisión igual a `hoy`.
- **Dado** dos altas exitosas, **cuando** se comparan sus facturas, **entonces** los
  números son distintos y crecientes.

**AC-019** · Reglas: BR-014

- **Dado** un alquiler de `2026-12-01` a `2026-12-03` con dos cubículos de tarifas
  `15000.00` y `20000.00`, **cuando** se emite la factura, **entonces** el total es
  `3 × (15000 + 20000) = 105000.00`.
- **Dado** un alquiler creado con 5 días de anticipación, **cuando** se emite la
  factura, **entonces** el total solo cuenta los días `desde..hasta` y no los días
  pendientes.

## RN-007 — Consulta de facturas

**AC-020** · Reglas: BR-013

- **Dado** un conjunto de facturas emitidas, **cuando** se listan, **entonces** cada
  línea muestra número, alquiler asociado, fecha de emisión, total y estado.
- **Dado** un número de factura existente, **cuando** se muestra, **entonces** se ven
  sus datos completos y los del alquiler asociado.
- **Dado** un número inexistente, **cuando** se intenta mostrar, **entonces** se
  rechaza con `MSG-041`.

## RN-008 — Aviso de factura

**AC-021** · Reglas: BR-021

- **Dado** un alta exitosa, **cuando** se crea el alquiler, **entonces** se envía un
  `InvoiceNotice` al contacto del cliente con el número y el total de la factura.
- **Dado** el mismo alquiler, **cuando** se repite el tick, **entonces** el
  `InvoiceNotice` no se vuelve a enviar.

## RN-009 — Aviso de entrega

**AC-022** · Reglas: BR-021, BR-027

- **Dado** un alquiler `PENDIENTE` con `desde = 2026-12-01`, **cuando** el reloj llega
  a `2026-11-30`, **entonces** se envía un `DeliveryReminder` con la dirección.
- **Dado** el mismo alquiler, **cuando** el reloj está en `2026-11-29` o vuelve a
  pasar por `2026-11-30`, **entonces** el `DeliveryReminder` no se envía ni se repite.

## RN-010 — Aviso de retiro

**AC-023** · Reglas: BR-021, BR-027

- **Dado** un alquiler con `hasta = 2026-12-03`, **cuando** el reloj llega a
  `2026-12-02`, **entonces** se envía un `PickupReminder` con la dirección.
- **Dado** el mismo alquiler, **cuando** el reloj está en `2026-12-01` o vuelve a
  pasar por `2026-12-02`, **entonces** el `PickupReminder` no se envía ni se repite.

## RN-011 — Vencimiento

**AC-024** · Reglas: BR-012, BR-021

- **Dado** un alquiler `VIGENTE` con `hasta = 2026-12-03`, **cuando** el reloj llega a
  `2026-12-04`, **entonces** pasa a `VENCIDO`, se envía `ExpiryNotice` y sus cubículos
  vuelven a `DISPONIBLE`.
- **Dado** el mismo alquiler, **cuando** el reloj está en `2026-12-03`, **entonces**
  sigue `VIGENTE` y no se envía `ExpiryNotice` (el `hasta` es inclusivo).
- **Dado** un alquiler ya `VENCIDO`, **cuando** se repite el tick, **entonces** no
  cambia de estado ni repite el aviso.

## RN-012 — Aviso de cancelación

**AC-025** · Reglas: BR-021

- **Dado** un alquiler activo, **cuando** se cancela, **entonces** se envía un
  `CancellationNotice` al contacto del cliente.
- **Dado** el mismo alquiler ya cancelado, **cuando** se repite el tick, **entonces**
  el `CancellationNotice` no se vuelve a enviar.

## RN-013 — Reloj externo por archivo

**AC-026** · Reglas: BR-022

- **Dado** `runtime/fecha.txt` con una fecha, **cuando** la app inicia, **entonces**
  el menú muestra esa fecha simulada.
- **Dado** un cambio de fecha hacia adelante en el archivo, **cuando** el menú itera,
  **entonces** el reloj avanza día por día y emite un `MSG-018` por cada día.
- **Dado** un salto de varios días que cruza recordatorios, **cuando** se aplica,
  **entonces** ningún aviso del ciclo de vida se pierde.
- **Dado** una fecha igual o anterior a la actual, **cuando** la app itera, **entonces**
  el tiempo no retrocede.

## RN-014 — CLI externa del reloj

**AC-027** · Reglas: BR-022

- **Dado** `qbgotec-clock show`, **cuando** se ejecuta, **entonces** muestra la fecha
  simulada sin modificarla.
- **Dado** `qbgotec-clock advance N`, **cuando** se ejecuta, **entonces** la fecha
  simulada avanza N días.
- **Dado** `qbgotec-clock set YYYY-MM-DD` con fecha posterior, **cuando** se ejecuta,
  **entonces** la fecha cambia; con fecha anterior, se rechaza.
- **Dado** el menú de alquileres, **cuando** se muestra, **entonces** no ofrece
  gestionar el tiempo.
- **Dado** un test de servicio, **cuando** necesita mover el reloj, **entonces** usa un
  `DateSource` falso y `SimulatedClock`, nunca un archivo real.

## RN-015 — Registro en archivos

**AC-028** · Reglas: BR-020

- **Dado** un alta, una edición, una baja, una cancelación o un tick, **cuando** la
  operación termina, **entonces** `logs/acciones.log` recibe una línea con la fecha
  simulada y el evento.
- **Dado** un aviso enviado, **cuando** termina el envío, **entonces**
  `logs/mensajes.log` recibe una línea con fecha simulada, evento, canal, destinatario
  y contenido.
- **Dado** un aviso repetido, **cuando** el tick vuelve a pasar, **entonces** no se
  agrega una segunda línea.

## RN-016 — Menú

**AC-029** · Reglas: —

- **Dado** la aplicación iniciada, **cuando** se muestra el menú, **entonces** se ven
  la fecha simulada, las opciones Clientes, Cubículos, Alquileres, Facturas y Salir.
- **Dado** el menú principal, **cuando** se ingresa la opción de Tiempo, **entonces**
  se informa `MSG-039`; esa gestión vive en la CLI externa del reloj.
- **Dado** una opción inexistente, **cuando** se ingresa, **entonces** se informa
  `MSG-039` y se vuelve al menú.
- **Dado** la opción Salir, **cuando** se ingresa, **entonces** la aplicación termina
  sin errores.

## RN-017 — Errores de dominio

**AC-030** · Reglas: BR-001 a BR-027

- **Dado** una operación inválida, **cuando** se ejecuta, **entonces** la salida
  contiene el código `MSG-###` correspondiente y el estado del sistema no cambia.
- **Dado** una entrada no numérica donde se espera un número, **cuando** se ingresa,
  **entonces** se informa `MSG-040` y se vuelve al menú.

## RN-018 — Reconciliación por tick

**AC-031** · Reglas: BR-022, BR-025

- **Dado** un alquiler `PENDIENTE` con `desde = hoy + 1`, **cuando** el reloj llega a
  `desde`, **entonces** pasa a `VIGENTE` sin aviso.
- **Dado** un alquiler `PENDIENTE` con `desde = hoy + 1` y `hasta = hoy + 2`, **cuando**
  el reloj avanza dos días de a uno, **entonces** pasa a `VIGENTE` y luego a
  `VENCIDO`, con un solo `ExpiryNotice`.
- **Dado** un tick repetido sobre alquileres terminales, **cuando** se ejecuta,
  **entonces** no hay transiciones ni avisos nuevos.

## RN-019 — Edición de dirección

**AC-032** · Reglas: BR-017

- **Dado** un alquiler activo, **cuando** se edita su dirección por una no vacía,
  **entonces** el listado muestra la dirección nueva.
- **Dado** un alquiler activo, **cuando** se intenta editar su período o sus
  cubículos, **entonces** la operación no existe en el menú y el servicio la rechaza
  con `MSG-038`.
- **Dado** un alquiler terminal, **cuando** se intenta editar su dirección,
  **entonces** se rechaza con `MSG-038`.

## RN-020 — Bajas lógicas e historial

**AC-033** · Reglas: BR-018, BR-019, BR-020

- **Dado** un cliente o cubículo sin alquileres activos, **cuando** se da de baja,
  **entonces** se marca como dado de baja y no se ofrece en altas nuevas.
- **Dado** un alquiler terminal que referencia una entidad dada de baja, **cuando** se
  lista el alquiler, **entonces** sus datos siguen visibles.
- **Dado** un cliente con alquileres activos o un cubículo `RESERVADO`, **cuando** se
  intenta la baja, **entonces** se rechaza con `MSG-035` o `MSG-036`.

## RN-021 — Siembra bajo demanda

**AC-034** · Reglas: BR-001 a BR-027

- **Dado** una app sin fixture pendiente, **cuando** se inicia, **entonces** los
  repositorios están vacíos y los listados informan `MSG-042` a `MSG-045`.
- **Dado** `make seed`, **cuando** se ejecuta, **entonces** se escribe un fixture con
  tres clientes, tres cubículos y un alquiler; la app en marcha no se ve afectada.
- **Dado** un fixture pendiente, **cuando** arranca la app, **entonces** aplica los
  datos a través de los servicios, muestra el alquiler `PENDIENTE` con su factura y
  consume el fixture.
- **Dado** la fecha simulada del archivo compartido, **cuando** se aplica el fixture,
  **entonces** el alquiler va de `hoy + 2` a `hoy + 4`.
- **Dado** un arranque posterior sin un `make seed` nuevo, **cuando** se lista,
  **entonces** la app vuelve a estar vacía.
- **Dado** un fixture malformado, **cuando** se carga, **entonces** se rechaza con
  `MSG-050` y no se crea ningún objeto.
