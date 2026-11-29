# Especificación Funcional — Examen Final 2026-11-26 (Alquiler de cubículos químicos)

> Fase 2 del trabajo. Traduce `registro-necesidades.md` (`RN`), `reglas-de-negocio.md`
> (`BR`) y `criterios-de-aceptacion.md` (`AC`) a algo que se pueda implementar y probar
> sin interpretar: **un menú, un contrato por operación, un catálogo de mensajes y un
> formato de salida**. Los tests asertan los códigos `MSG-###` de este documento como
> subcadenas; por eso cada mensaje tiene identificador estable.
>
> Este documento no decide principios de diseño (eso vive en `docs/adr/`) ni el modelo
> de clases (eso vive en `docs/diagrams/`). Decide **comportamiento observable**.

## 1. Alcance

| Cubre | No cubre |
|-------|----------|
| Menú principal y submenús | Modelo de clases y relaciones (diagramas `.puml`) |
| Contrato de entrada/salida por operación | Estrategia de errores en C++ (`ADR-0004`) |
| Catálogo de mensajes en español | Persistencia (en memoria, `RNF-012`) |
| Formato exacto de listados y facturas | Reloj compartido por archivo (`ADR-0006`) |
| Reglas de lectura y normalización de entrada | Cobertura y capas de prueba (`docs/idea.md`) |

## 2. Arranque

1. La aplicación lee `runtime/fecha.txt` con `FileDate`; si no existe, lo crea con la
   fecha del sistema. Crea el sistema en memoria: repositorios, `SimulatedClock` con
   esa fecha, `Scheduler`, `InvoiceService`, `RentalService` y los tres canales mock.
2. Los canales se envuelven en `LoggingMessage`, que escribe en `logs/mensajes.log`.
   `FileLogger` escribe en `logs/acciones.log`.
3. Si existe `runtime/seed.fixture`, la aplicación lo carga, aplica el fixture a
   través de los servicios y lo consume (`ADR-0008`). Sin fixture, los repositorios
   quedan vacíos.
4. Se muestra el menú principal con la fecha simulada.
5. Al salir, la aplicación termina sin borrar nada: los logs y el archivo de fecha
   quedan en disco; los datos en memoria se descartan. `make clean` borra todos los
   archivos de `runtime/` y `logs/`.

## 3. Menú

### 3.1 Menú principal

```text
=== QBIGOTec — Alquiler de cubículos ===
Fecha simulada: 2026-11-28
1. Clientes
2. Cubículos
3. Alquileres
4. Facturas
0. Salir
Opción:
```

### 3.2 Submenú Clientes

```text
--- Clientes ---
1. Alta
2. Listar
3. Editar
4. Baja lógica
0. Volver
```

### 3.3 Submenú Cubículos

```text
--- Cubículos ---
1. Alta
2. Listar
3. Editar
4. Baja lógica
0. Volver
```

### 3.4 Submenú Alquileres

```text
--- Alquileres ---
1. Alta (emite factura)
2. Listar
3. Editar dirección
4. Cancelar
0. Volver
```

No existe edición de período ni de cubículos: la factura congela esos términos
(`BR-015`, `BR-017`).

### 3.5 Submenú Facturas

```text
--- Facturas ---
1. Listar
2. Mostrar
0. Volver
```

### 3.6 Reloj externo (fuera del menú)

El tiempo no se gestiona desde la app de alquileres. Se usa el ejecutable
`qbgotec-clock`, que comparte `runtime/fecha.txt` con la app:

```text
qbgotec-clock show              # muestra la fecha simulada
qbgotec-clock advance [N]       # adelanta N días (por defecto 1)
qbgotec-clock set YYYY-MM-DD    # fija una fecha posterior a la actual
```

Desde `make`: `make clock`, `make advance DAYS=N` y `make set-date DATE=YYYY-MM-DD`.
No hay submenú Tiempo ni opción de activar/desactivar un timer (`RN-014`, `ADR-0006`).

## 4. Reglas de entrada

| Dato | Formato | Normalización |
|------|---------|---------------|
| Opción de menú | entero | Se lee la línea completa; vacío o no numérico → `MSG-040`. |
| Identificador | entero positivo | Se lee la línea completa; inválido → `MSG-040`. |
| Fecha | `YYYY-MM-DD` | Se valida el calendario (mes 1–12, día válido, año bisiesto). Inválida → `MSG-049`. |
| Importe | decimal con `.` o `,` | Hasta dos decimales; se convierte a centavos. Inválido o ≤ 0 → `MSG-023`. |
| Canal | `1` WhatsApp, `2` Facebook, `3` Instagram | Otro valor → `MSG-021`. |
| Lista de cubículos | identificadores separados por coma | Se ignoran espacios; vacío → `MSG-027`. |
| Dirección / nombre / código | texto libre | Se recorta el espacio de los extremos; vacío → el error de la operación. |

Los textos se muestran en español; los identificadores de código y los nombres de
clases quedan en inglés (`RNF-006`).

## 5. Catálogo de mensajes

Cada línea de salida que el operador necesita interpretar lleva un código estable.
El formato es `MSG-###: texto`. Los tests buscan el código como subcadena.

### 5.1 Operaciones exitosas

| Código | Texto |
|--------|-------|
| `MSG-001` | Operación completada. |
| `MSG-002` | Cliente registrado. |
| `MSG-003` | Cliente actualizado. |
| `MSG-004` | Cliente dado de baja. |
| `MSG-005` | Cubículo registrado. |
| `MSG-006` | Cubículo actualizado. |
| `MSG-007` | Cubículo dado de baja. |
| `MSG-010` | Alquiler registrado y facturado. |
| `MSG-011` | Alquiler cancelado. |
| `MSG-012` | Dirección del alquiler actualizada. |
| `MSG-018` | Tick aplicado. Fecha simulada: {fecha}. |
| `MSG-019` | Factura emitida. |

### 5.2 Errores de validación

| Código | Texto |
|--------|-------|
| `MSG-020` | El nombre del cliente no puede estar vacío. |
| `MSG-021` | El contacto no es válido para el canal elegido. |
| `MSG-022` | El código del cubículo es obligatorio y debe ser único. |
| `MSG-023` | La tarifa diaria debe ser mayor que cero. |
| `MSG-024` | El cliente no existe o está dado de baja. |
| `MSG-025` | El cubículo no existe o está dado de baja. |
| `MSG-026` | El alquiler no existe. |
| `MSG-027` | El alquiler debe tener al menos un cubículo. |
| `MSG-028` | El alquiler no puede repetir cubículos. |
| `MSG-029` | El cubículo no está disponible. |
| `MSG-030` | La fecha de inicio no puede ser anterior a hoy. |
| `MSG-031` | La fecha de inicio no puede superar los 5 días de anticipación. |
| `MSG-032` | La fecha de fin debe ser posterior a la de inicio. |
| `MSG-033` | El período no puede superar los 30 días. |
| `MSG-034` | La dirección de entrega no puede estar vacía. |
| `MSG-035` | No se puede dar de baja un cliente con alquileres activos. |
| `MSG-036` | No se puede dar de baja un cubículo reservado. |
| `MSG-037` | El alquiler ya está vencido o cancelado. |
| `MSG-038` | Solo se puede editar la dirección de un alquiler activo. |
| `MSG-039` | Opción inválida. |
| `MSG-040` | Entrada inválida: se esperaba un número. |
| `MSG-041` | La factura no existe. |
| `MSG-046` | El alquiler ya tiene una factura emitida. |
| `MSG-049` | Fecha inválida: se esperaba `YYYY-MM-DD`. |
| `MSG-050` | Fixture de demostración inválido. |

### 5.3 Consultas vacías

| Código | Texto |
|--------|-------|
| `MSG-042` | No hay clientes activos. |
| `MSG-043` | No hay cubículos activos. |
| `MSG-044` | No hay alquileres registrados. |
| `MSG-045` | No hay facturas emitidas. |

### 5.4 Avisos (contenido de `Notification`)

El cuerpo de cada aviso se registra en `logs/mensajes.log` y se muestra en consola.
Cada envío se anota con el código `MSG-060` (`Aviso enviado.`) seguido del canal y el
destino. El código del evento es el identificador estable; el texto puede cambiar sin
romper tests.

| Evento | Cuerpo |
|--------|--------|
| `InvoiceNotice` | `Factura {número} emitida por {total}. Período {desde} a {hasta}.` |
| `DeliveryReminder` | `Recordatorio: mañana entregamos {cubículos} en {dirección}.` |
| `PickupReminder` | `Recordatorio: mañana retiramos {cubículos} en {dirección}.` |
| `ExpiryNotice` | `El alquiler del período {desde} a {hasta} venció. Coordinamos el retiro en {dirección}.` |
| `CancellationNotice` | `El alquiler del período {desde} a {hasta} fue cancelado.` |

## 6. Formatos de salida

### 6.1 Listado de clientes

```text
[1] Acme | WhatsApp: +5491155550001
[2] Beta SA | Instagram: beta.sa
```

Solo se listan clientes activos. Sin clientes: `MSG-042`.

### 6.2 Listado de cubículos

```text
[1] QR-001 | ARS 15000.00/día | DISPONIBLE
[2] QR-002 | ARS 20000.00/día | RESERVADO
```

Sin cubículos: `MSG-043`.

### 6.3 Listado de alquileres

```text
[1] Cliente: Acme | Cubículos: QR-001, QR-002
    Período: 2026-12-01 -> 2026-12-03 (3 días) | Dirección: Av. Siempre Viva 742
    Estado: PENDIENTE | Factura: F-0001 | PAID | ARS 105000.00
```

Los alquileres terminales se siguen mostrando, incluso si su cliente o sus cubículos
fueron dados de baja después (`BR-020`). Sin alquileres: `MSG-044`.

### 6.4 Listado de facturas

```text
[F-0001] Alquiler: 1 | Cliente: Acme | Emitida: 2026-11-28 | ARS 105000.00 | PAID
```

Sin facturas: `MSG-045`.

### 6.5 Detalle de factura

```text
Factura F-0001
Alquiler: 1 | Cliente: Acme
Emitida: 2026-11-28
Período: 2026-12-01 -> 2026-12-03 (3 días)
Cubículos: QR-001 (ARS 15000.00/día), QR-002 (ARS 20000.00/día)
Total: ARS 105000.00
Estado: PAID
```

Si la factura fue reintegrada, la última línea dice `Estado: REFUNDED`.

### 6.6 Confirmación de alta de alquiler

```text
MSG-010: Alquiler registrado y facturado.
Factura F-0001 | Total: ARS 105000.00 | Estado: PAID
```

### 6.7 Confirmación de cancelación

```text
MSG-011: Alquiler cancelado.
Factura F-0001 | REFUNDED (reintegro total)
```

o, si el alquiler ya había comenzado:

```text
MSG-011: Alquiler cancelado.
Factura F-0001 | PAID (sin reintegro)
```

## 7. Contratos por operación

### 7.1 Clientes

| Operación | Entrada | Salida | Errores |
|-----------|---------|--------|---------|
| Alta | nombre; canal; dato | `MSG-002` + línea del cliente | `MSG-020`, `MSG-021` |
| Listar | — | listado o `MSG-042` | — |
| Editar | id; nombre; canal; dato | `MSG-003` | `MSG-020`, `MSG-021`, `MSG-024` |
| Baja lógica | id | `MSG-004` | `MSG-024`, `MSG-035` |

El alta asigna un identificador autoincremental. La baja marca `deleted` y conserva
el objeto para el historial.

### 7.2 Cubículos

| Operación | Entrada | Salida | Errores |
|-----------|---------|--------|---------|
| Alta | código; tarifa | `MSG-005` + línea | `MSG-022`, `MSG-023` |
| Listar | — | listado o `MSG-043` | — |
| Editar | id; código; tarifa | `MSG-006` | `MSG-022`, `MSG-023`, `MSG-025` |
| Baja lógica | id | `MSG-007` | `MSG-025`, `MSG-036` |

La edición no permite cambiar el estado. Un cubículo `RESERVADO` conserva ese estado
aunque se editen código o tarifa.

### 7.3 Alquileres

| Operación | Entrada | Salida | Errores |
|-----------|---------|--------|---------|
| Alta | id cliente; ids cubículos; `desde`; `hasta`; dirección | `MSG-010` + factura | `MSG-024`, `MSG-025`, `MSG-027` a `MSG-034` |
| Listar | — | listado o `MSG-044` | — |
| Editar dirección | id; dirección | `MSG-012` | `MSG-026`, `MSG-034`, `MSG-038` |
| Cancelar | id | `MSG-011` + estado de factura | `MSG-026`, `MSG-037` |

El alta valida, en este orden: cliente activo, cubículos existentes y activos, al
menos uno, sin duplicados, fechas (`desde >= hoy`, `desde - hoy <= 5`, `desde <
hasta`, `hasta - desde + 1 <= 30`), dirección no vacía y disponibilidad. Recién
entonces reserva y emite la factura. Cualquier fallo deja el sistema sin cambios
(`BR-023`).

### 7.4 Facturas

| Operación | Entrada | Salida | Errores |
|-----------|---------|--------|---------|
| Listar | — | listado o `MSG-045` | — |
| Mostrar | número `F-####` | detalle | `MSG-041` |

Las facturas son de solo lectura. El único cambio de estado es `PAID → REFUNDED`,
producido por una cancelación anterior a `desde`.

## 8. Reloj externo y tick

1. `runtime/fecha.txt` contiene la fecha simulada en formato `YYYY-MM-DD`. La CLI del
   reloj es el único medio para cambiarla y solo lo hacia adelante.
2. En cada iteración del menú, `App` consulta `DateSource` y llama a
   `Scheduler::advanceTo(fecha)`.
3. El `Scheduler` avanza **un día por vez** y llama a `RentalService::tick()` en cada
   día; así un salto de varios días no omite recordatorios.
4. Si la fecha del archivo es igual o anterior a la del reloj interno, no hay avance:
   el tiempo nunca retrocede.
5. `tick()` recorre los alquileres en orden de creación y aplica, por cada uno:
   - si `PENDIENTE` y `hoy >= desde` → `VIGENTE`;
   - si es el día anterior a `desde` → `DeliveryReminder`;
   - si es el día anterior a `hasta` → `PickupReminder`;
   - si `VIGENTE` y `hoy > hasta` → `VENCIDO`, libera cubículos y `ExpiryNotice`.
6. Los alquileres terminales se omiten. Repetir el tick no repite transiciones ni
   avisos (`BR-022`).
7. Cada día avanzado imprime `MSG-018` con la fecha nueva.

## 9. Logs

| Archivo | Contenido | Formato de línea |
|---------|-----------|------------------|
| `logs/acciones.log` | Altas, ediciones, bajas, cancelaciones, ticks y transiciones. | `[YYYY-MM-DD] MSG-### texto` |
| `logs/mensajes.log` | Avisos enviados. | `[YYYY-MM-DD] Evento Canal Destinatario: cuerpo` |

Los dos archivos se abren en modo append y usan la fecha de `Clock.today()`, no la del
sistema operativo. Cuando se aplica un fixture, la siembra deja sus eventos en estos archivos.
`logs/` está en `.gitignore` y no es persistencia del dominio; `make clean` lo borra
junto con `runtime/`.

## 10. Trazabilidad

| Requisito | Criterios | Reglas |
|-----------|-----------|--------|
| RN-001 | AC-001 a AC-004 | BR-001, BR-002, BR-018, BR-020 |
| RN-002 | AC-005 a AC-008 | BR-003, BR-004, BR-019, BR-024 |
| RN-003 | AC-009 a AC-013 | BR-005 a BR-011, BR-023, BR-025 |
| RN-004 | AC-014 | BR-020 |
| RN-005 | AC-015 a AC-017 | BR-012, BR-016, BR-026 |
| RN-006 | AC-018, AC-019 | BR-013, BR-014, BR-015 |
| RN-007 | AC-020 | BR-013 |
| RN-008 a RN-012 | AC-021 a AC-025 | BR-021, BR-027 |
| RN-013, RN-014 | AC-026, AC-027 | BR-022 |
| RN-021 | AC-034 | BR-001 a BR-027 |
| RN-015 | AC-028 | BR-020 |
| RN-016 | AC-029 | — |
| RN-017 | AC-030 | BR-001 a BR-027 |
| RN-018 | AC-031 | BR-022, BR-025 |
| RN-019 | AC-032 | BR-017 |
| RN-020 | AC-033 | BR-018, BR-019, BR-020 |
