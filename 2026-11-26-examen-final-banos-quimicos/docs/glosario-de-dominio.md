# Glosario de Dominio — Examen Final 2026-11-26 (Alquiler de cubículos químicos)

> Nomenclatura del sistema. Los identificadores de código son en inglés; la
> documentación y los textos de interfaz se mantienen en español. La columna
> "Término en la consigna" mantiene la trazabilidad con `docs/idea.md`. Esta versión
> recoge solo los términos ya cerrados; se amplía a medida que el grilling resuelve
> decisiones.

## Términos del dominio

| Término (código) | Término en la consigna | Definición |
|------------------|------------------------|------------|
| `Client` | Cliente | Origen de la solicitud y destino del aviso. Tiene un `Contact` preferido. |
| `Contact` | Dato de contacto | Value object que encapsula el canal de aviso y el dato validado para ese canal (teléfono para WhatsApp, usuario para Facebook o Instagram). Evita que canal y dato se desincronicen. |
| `PortableRestroom` | Cubículo / Baño | Recurso escaso: una unidad de saneamiento portátil. "Cubículo" y "baño" son el mismo concepto en la consigna. Tiene una `dailyRate` que se usa para facturar. |
| `Rental` | Alquiler | Une un `Client` con uno o más `PortableRestroom` y un período `desde`/`hasta`, con un `address` de entrega obligatorio. El período `desde`/`hasta` es la ventana vigente (hasta 30 días inclusive); la ventana pendiente es de hasta 5 días antes de `desde`. Es la pieza central del dominio: decide el contenido de los avisos de su ciclo de vida y dispara el envío. La `Invoice` congela el período y el conjunto de cubículos. |
| `Message` | Mensaje / Aviso | Canal de salida para avisos. Recibe un `Notification`; las implementaciones concretas son WhatsApp, Facebook e Instagram. |
| `Notification` | Aviso | Value object `{event, contact, body}`: qué aviso, a quién y con qué contenido. El canal lo aporta la implementación de `Message`. |
| `NotificationEvent` | — | Enumeración de los avisos del ciclo de vida: `InvoiceNotice`, `DeliveryReminder`, `PickupReminder`, `ExpiryNotice`, `CancellationNotice`. |
| `Invoice` | Factura | Documento de pago total, 1:1 con el `Rental`, numerado automáticamente y `PAID` al crear. El total cubre solo los días del período vigente (`desde..hasta` inclusive), no los días pendientes. Congela el período y el conjunto de cubículos; pasa a `REFUNDED` si el alquiler se cancela antes de `desde`. |
| `Money` | Importe | Value object inmutable en centavos, sin punto flotante; el sistema opera en ARS. |
| `DailyRate` | Tarifa diaria | Precio por cubículo por día; vive en `PortableRestroom` y alimenta el total de la `Invoice`. |
| `PAID` | Pagada | Estado de una `Invoice` pagada por adelantado al crear el alquiler. |
| `REFUNDED` | Reintegrada | Estado de una `Invoice` devuelta por una cancelación anterior a `desde`. |
| `Clock` | Reloj | Puerto que devuelve la fecha de hoy. El dominio nunca lee el reloj del sistema operativo. |
| `DateSource` | Fuente de fecha | Puerto que la app consulta para saber qué fecha quiere el operador. Lo implementa `FileDate` y un doble en los tests. |
| `Logger` | Registro | Puerto de observabilidad que registra eventos del dominio y del servicio. |
| `sentEvents` | — | Conjunto de `NotificationEvent` ya enviados por el `Rental`; impide duplicar un aviso. |
| `PENDIENTE` | Pendiente | Alquiler activo cuyo `desde` todavía no llegó; la ventana pendiente es de hasta 5 días antes de `desde`. Sus cubículos están reservados. |
| `VIGENTE` | Vigente | Alquiler activo cuyo período ya comenzó y todavía no venció. Sus cubículos están reservados. |
| `VENCIDO` | Vencido | Alquiler terminal: `hoy > hasta`, avisó y liberó sus cubículos. |
| `CANCELADO` | Cancelado | Alquiler terminal: se canceló antes de vencer, avisó y liberó sus cubículos. |
| `DISPONIBLE` | Disponible | Cubículo que ningún alquiler activo compromete, sin importar la fecha del período. |
| `RESERVADO` | Reservado | Cubículo comprometido por un alquiler activo (`PENDIENTE` o `VIGENTE`), sin importar la fecha del período. |

## Avisos del ciclo de vida

| Término (código) | Término en la consigna | Definición |
|------------------|------------------------|------------|
| `InvoiceNotice` | Aviso de factura | Se envía al crear el `Rental`, con el número y el total de la `Invoice`. |
| `DeliveryReminder` | Aviso de entrega | Se envía el día anterior a `desde` (`hoy == desde - 1`). |
| `PickupReminder` | Aviso de retiro | Se envía el día anterior a `hasta` (`hoy == hasta - 1`). |
| `ExpiryNotice` | Aviso de vencimiento | Se envía cuando `hoy > hasta`, al pasar el alquiler a `VENCIDO`. |
| `CancellationNotice` | Aviso de cancelación | Se envía al cancelar un alquiler `PENDIENTE` o `VIGENTE`. |

## Términos técnicos del diseño

| Término (código) | Término en la consigna | Definición |
|------------------|------------------------|------------|
| `Scheduler` | — | Aplica `advanceTo(fecha)`: avanza el reloj simulado un día por vez y llama a `tick()` en cada día. Es el único camino de avance del tiempo. |
| `SimulatedClock` | — | Implementación de `Clock` con una fecha propia que avanza un día por vez. |
| `FileDate` | — | Adaptador que lee y escribe `runtime/fecha.txt`. Implementa `DateSource`; crea el archivo con la fecha del sistema si falta. |
| `qbgotec-clock` | — | CLI externa del reloj: `show`, `advance N` y `set YYYY-MM-DD`. Solo adelanta la fecha. |
| `DemoFixture` | Fixture de demostración | Datos puros de la siembra: clientes, cubículos y un alquiler con desplazamientos de días relativos. Vive en `ports/SeedStore.hpp`. |
| `SeedStore` | — | Puerto que separa al productor del fixture (la CLI) de su consumidor (la app): `hasPending`, `load`, `save` y `consume`. |
| `Seeder` | Siembra | Servicio que aplica un `DemoFixture` a través de los servicios, respetando validaciones y logs. |
| `FileSeedStore` | — | Adaptador que guarda el fixture en `runtime/seed.fixture`. |
| `qbgotec-seed` | — | CLI de desarrollo: `write`, `show` y `clear`. Se usa con `make seed` y `make unseed`. |
| `Puerto` | — | Interfaz del lado del core (`Clock`, `DateSource`, `Message`, `Logger`, repositorios, `MessageFactory`). Los adaptadores la implementan. |
| `Adaptador` | — | Implementación concreta de un puerto: consola, canales, logs, reloj, repositorios en memoria. |
| `LoggingMessage` | — | Decorador de `Message` que delega el envío al canal concreto y registra el aviso. |
| `FileLogger` | — | Implementación de `Logger` que escribe en `logs/*.log`. |
| `App` | — | Borde estable de la consola; recibe `std::istream&` y `std::ostream&`. |
| `Service` | Servicio | Coordina las operaciones, aplica las reglas y dispara el tick del reloj. |
| `InvoiceService` | — | Crea la `Invoice` y emite el `InvoiceNotice`; el `Rental` no emite ese aviso. |
| `DomainError` | — | Excepción del dominio que rechaza una operación inválida; lleva un código `MSG-###`. |
| `MSG-###` | — | Código estable del catálogo de mensajes; las pruebas asertan sobre él y no sobre el texto en español. |

## Términos que NO se usan en código

| No usar | Usar en su lugar | Motivo |
|---------|------------------|--------|
| `Cubicle`, `Toilet`, `Restroom`, `Bathroom` | `PortableRestroom` | Un solo nombre para el recurso; la consigna usa "cubículo" y "baño" para lo mismo. |
| `Customer`, `User` | `Client` | `Client` es el término fijado por el enunciado; los otros sugieren otro concepto. |
| `Reservation`, `Booking` | `Rental` | `Rental` es el término fijado; `Booking` sugiere una agenda por período que no existe en este alcance. |
| `Notification` como sinónimo de canal | `Message` (puerto) / `Notification` (value object) | `Message` es el canal; `Notification` es el value object que se envía. |
| `Notifier`, `Sender` | `Message` | Un solo nombre para el puerto de salida. |
| `Clock` como `now()` del sistema | `Clock.today()` inyectado | El dominio no consulta el reloj del sistema operativo. |
| Timer dentro del menú | `qbgotec-clock` + `DateSource` | El tiempo se controla desde otra terminal, sin mezclarlo con los alquileres. |
| `Log` como tipo | `Logger` (puerto) | "log" queda solo para los archivos de `logs/`. |
