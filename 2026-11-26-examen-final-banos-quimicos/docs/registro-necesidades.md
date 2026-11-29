# Registro de Necesidades — Examen Final 2026-11-26 (Alquiler de cubículos químicos)

> Derivado de `docs/idea.md` y de las decisiones del grilling registradas en
> `docs/adr/`. Los requisitos funcionales (`RN-###`) describen qué debe poder hacer el
> sistema; las reglas de negocio (`BR-###`) viven en `reglas-de-negocio.md` y su
> aceptación en `criterios-de-aceptacion.md` (`AC-###`).
>
> La columna *Origen* distingue lo que pide el enunciado de lo que se deriva de él o
> de una decisión nuestra.

## Requisitos funcionales

| ID | Requisito | Prioridad | Origen |
|----|-----------|-----------|--------|
| RN-001 | El sistema debe permitir dar de alta, listar, editar y dar de baja lógicamente `Client`, con nombre y `Contact` preferido. | Alta | Enunciado (cargar clientes) + CRUD nuestro |
| RN-002 | El sistema debe permitir dar de alta, listar, editar datos y dar de baja lógicamente `PortableRestroom`, con código y `dailyRate`. | Alta | Enunciado (cargar cubículos) + CRUD nuestro |
| RN-003 | El sistema debe permitir crear un `Rental` con un `Client`, uno o más `PortableRestroom`, un período `desde`/`hasta` y un `address` de entrega. | Alta | Enunciado (cargar alquileres) |
| RN-004 | El sistema debe listar los alquileres con datos del cliente, de los cubículos, período, estado, dirección y total/estado de la factura. | Alta | Enunciado (mostrar alquileres) |
| RN-005 | El sistema debe permitir cancelar un alquiler `PENDIENTE` o `VIGENTE`; la cancelación libera los cubículos y emite un aviso. | Alta | Decisión nuestra |
| RN-006 | El sistema debe emitir una `Invoice` 1:1 al crear el alquiler, numerada automáticamente, `PAID` y por el total del período vigente. | Alta | Requisito emergente (ADR-0001) |
| RN-007 | El sistema debe listar y mostrar facturas en modo lectura. | Media | Derivado de RN-006 |
| RN-008 | El sistema debe enviar un `InvoiceNotice` al crear el alquiler. | Alta | ADR-0001 |
| RN-009 | El sistema debe enviar un `DeliveryReminder` el día anterior a `desde`. | Alta | ADR-0001 |
| RN-010 | El sistema debe enviar un `PickupReminder` el día anterior a `hasta`. | Alta | ADR-0001 |
| RN-011 | El sistema debe enviar un `ExpiryNotice` cuando `hoy > hasta`, pasar el alquiler a `VENCIDO` y liberar sus cubículos. | Alta | Enunciado (aviso al vencer) |
| RN-012 | El sistema debe enviar un `CancellationNotice` al cancelar un alquiler activo. | Alta | Decisión nuestra |
| RN-013 | El sistema debe tomar la fecha simulada de un archivo compartido (`runtime/fecha.txt`) y avanzar día por día cuando cambie. | Alta | Enunciado (demostración) + ADR-0006 |
| RN-014 | El sistema debe ofrecer una CLI externa (`qbgotec-clock`) para consultar y adelantar la fecha, sin controles de tiempo en el menú de alquileres. | Alta | Preferencia del usuario (ADR-0006) |
| RN-015 | El sistema debe registrar acciones y mensajes en `logs/acciones.log` y `logs/mensajes.log`. | Media | Decisión nuestra |
| RN-016 | El sistema debe ofrecer un menú principal con submenús y una opción de salida. | Alta | Necesario para operar la app |
| RN-017 | El sistema debe rechazar operaciones inválidas con un `DomainError` que lleva un código `MSG-###`. | Alta | ADR-0004 |
| RN-018 | El sistema debe reconciliar los alquileres en cada tick: `PENDIENTE → VIGENTE` al llegar `desde` y `VIGENTE → VENCIDO` cuando `hoy > hasta`, de forma idempotente. | Alta | Enunciado (vencimiento) |
| RN-019 | El sistema debe permitir editar la dirección de un alquiler activo, pero no su período ni su conjunto de cubículos. | Media | ADR-0001 |
| RN-020 | Las bajas de clientes y cubículos deben ser lógicas y el historial de alquileres terminales debe seguir mostrando sus datos. | Media | Decisión nuestra |
| RN-021 | El sistema debe permitir preparar bajo demanda un fixture con clientes, cubículos y un alquiler de demostración, y cargarlo en el próximo arranque a través de los servicios. | Alta | Decisión nuestra (ADR-0008) |

## Requisitos no funcionales

| ID | Requisito | Prioridad |
|----|-----------|-----------|
| RNF-001 | C++17, `g++`, STL únicamente; sin dependencias externas de ejecución. | Alta |
| RNF-002 | CMake genera el build; GNU Make es el task runner con `help`, `build`, `run`, `test`, `test-filter`, `coverage`, `clock`, `advance`, `set-date`, `logs`, `seed`, `unseed` y `clean`. | Alta |
| RNF-003 | Compilar sin advertencias con `-Wall -Wextra`. | Alta |
| RNF-004 | Layout hexagonal: `include/{domain,ports,application,adapters,composition,shared}`, `src/` espejo y `tests/{domain,application,adapters,integration,support}`; `build/` fuera del árbol versionado. | Alta |
| RNF-005 | GoogleTest 1.18 instalado a nivel sistema (`find_package(GTest REQUIRED)`); CTest ejecuta. No se vendoriza. | Alta |
| RNF-006 | Identificadores de código en inglés; documentación y textos de interfaz en español. | Media |
| RNF-007 | Arquitectura hexagonal: dominio puro, servicios de aplicación, consola como adaptador y `Message`, `Clock`, `Logger` como puertos. | Alta |
| RNF-008 | Pruebas en tres capas (dominio, servicio, integración de consola) con `make test` sin contenedores. | Alta |
| RNF-009 | Diagramas como `.puml` en `docs/diagrams/`, con el `.svg` renderizado versionado. | Media |
| RNF-010 | Cobertura de líneas ≥ 80 % sobre `src/` como referencia opcional (excluye `main.cpp` y el bucle del menú). | Media |
| RNF-011 | `logs/` es salida de ejecución, no persistencia; va en `.gitignore`. | Media |
| RNF-012 | Persistencia en memoria; los únicos archivos son los logs, `runtime/fecha.txt` y el fixture de desarrollo `runtime/seed.fixture`. | Alta |
| RNF-013 | `App(std::istream&, std::ostream&)` es el borde estable; los tests usan streams, nunca `stdin`. | Alta |
| RNF-014 | Sin hilos: la app sondea el archivo de fecha en cada iteración del menú (ADR-0006). | Media |

## Fuera de alcance

| Tema | Por qué queda afuera |
|------|----------------------|
| Disponibilidad por período / agenda | La reserva es binaria: un alquiler activo compromete el cubículo (ADR-0002). |
| Estados físicos `EN_USO` / `EN_RETIRO` | La logística se representa con avisos; el cubículo sigue `RESERVADO` hasta la salida terminal. |
| Pasarela de pago, pagos parciales, notas de crédito | La factura es de pago total y los términos financieros quedan congelados (ADR-0001). |
| Devoluciones proporcionales | Solo hay reintegro total antes de `desde` (ADR-0001). |
| Varios canales por cliente | Cada cliente tiene un `Contact` preferido (ADR-0003). |
| Persistencia en base de datos | El alcance es en memoria; los logs no son persistencia del dominio. |
| Autenticación, usuarios y roles | App de consola de un solo operador. |
| Integraciones reales con WhatsApp/Facebook/Instagram | Los canales son mocks (enunciado). |
| Edición de período o cubículos después de facturar | La factura congela los términos financieros (ADR-0001). |
| Timer dentro del menú de alquileres | El tiempo lo controla una CLI externa por archivo (ADR-0006). |
| Direcciones estructuradas | `address` es texto libre obligatorio. |
| Histórico de tarifas | La factura guarda el total; no hay catálogo de precios históricos. |

## Decisiones de diseño

| ID | Decisión | Ver |
|----|----------|-----|
| RD-001 | Alcance ampliado con facturación y avisos de entrega/retiro. | `docs/adr/0001-alcance-facturacion-y-avisos.md` |
| RD-002 | Estado del cubículo almacenado y disponibilidad binaria. | `docs/adr/0002-estado-y-disponibilidad-del-cubiculo.md` |
| RD-003 | Canal de aviso por cliente y contrato `Notification`. | `docs/adr/0003-canal-de-aviso-por-cliente.md` |
| RD-004 | Errores de dominio con códigos `MSG-###`. | `docs/adr/0004-estrategia-de-errores.md` |
| RD-005 | Reloj simulado y timer loop-check (supersedida). | `docs/adr/0005-reloj-simulado-y-timer.md` |
| RD-006 | Reloj externo por archivo, sin timer en el menú. | `docs/adr/0006-reloj-externo-y-sin-timer.md` |
| RD-007 | Siembra de datos de demostración a través de servicios (supersedida). | `docs/adr/0007-siembra-de-datos-de-demostracion.md` |
| RD-008 | Siembra bajo demanda desde CLI de desarrollo con store desacoplado. | `docs/adr/0008-siembra-bajo-demanda.md` |
