# Examen Final 2026-11-26 — Alquiler de cubículos químicos

> Algoritmos y Estructuras de Datos II — Unidad 08. Fecha: 2026-11-26.

Aplicación de consola (CLI de menú interactivo) para gestionar el alquiler de
cubículos sanitarios portátiles de QBIGOTec: clientes, cubículos, alquileres con
factura y avisos por WhatsApp/Facebook/Instagram. El reloj simulado se controla desde
una CLI externa que comparte un archivo de fecha con la app.

## Stack y dependencias

- C++17, `g++`, STL únicamente.
- `CMake` genera el build; `Make` orquesta; `GoogleTest 1.18` (instalado a nivel
  sistema, `find_package(GTest REQUIRED)`) prueba; `CTest` ejecuta un caso por test.
- Persistencia **en memoria**: los únicos archivos son los logs, `runtime/fecha.txt`
  y el fixture de desarrollo `runtime/seed.fixture`.
- `gcov` + `gcovr` (vía `nix-shell -p gcovr`) miden la cobertura.

## Requisitos previos

```bash
g++ cmake make
# GoogleTest 1.18 instalado a nivel sistema
```

Para cobertura:

```bash
nix-shell -p gcovr
```

## Estructura del proyecto

```text
CMakeLists.txt            # configuración del build (fuentes por capa)
Makefile                  # task runner (make help)
include/
  domain/                 # entidades y value objects
  ports/                  # Clock, DateSource, Message, Logger, repositorios, MessageFactory, SeedStore
  application/            # servicios, Scheduler, Seeder
  adapters/               # App, ClockCli, canales, logs, reloj, repositorios en memoria
  composition/            # System (ensamblado de dependencias)
  shared/                 # catálogo de mensajes y utilidades de texto
src/                      # espejo de include/ + main.cpp, main_clock.cpp y main_seed.cpp
tests/
  domain/ application/ adapters/ integration/ support/
docs/                     # idea, requisitos, reglas, criterios, ADR y diagramas
build/                    # artefactos de build (gitignorado)
logs/                     # salida de ejecución (gitignorado)
runtime/fecha.txt         # fecha simulada compartida (gitignorado)
runtime/seed.fixture      # fixture de demostración pendiente (gitignorado)
```

## Targets de `make`

`make` sin argumentos muestra la ayuda con todas las descripciones.

| Target | Descripción |
|--------|-------------|
| `help` | Muestra los targets disponibles. |
| `build` | Configura con CMake y compila (`Debug`, `-Wall -Wextra -Wpedantic`). |
| `run` | Abre el menú de alquileres (vacío, salvo que haya un fixture pendiente). |
| `seed` | Prepara el fixture de demostración para el próximo arranque. |
| `unseed` | Descarta el fixture pendiente. |
| `clock` | Muestra la fecha simulada. |
| `advance` | Avanza `DAYS` días (por defecto 1). |
| `set-date` | Fija la fecha simulada (`DATE=YYYY-MM-DD`); solo hacia adelante. |
| `logs` | Muestra las últimas líneas de los logs. |
| `test` | Compila y corre las pruebas con CTest: un caso por `TEST`. |
| `test-filter` | Corre un subconjunto (`FILTER=AppTest`). |
| `coverage` | Mide líneas de `src/` con `gcovr` (umbral 80 %, excluye `main*`). |
| `clean` | Borra `build/`, `build-coverage/`, `logs/` y `runtime/`. |
| `clean-build` | Borra solo los directorios de build. |

## Uso

```bash
make run        # arranca vacío
make seed       # prepara los datos de demostración
make run        # esta vez arranca con los datos; el fixture se consume
```

El menú principal muestra la fecha simulada y cuatro secciones: Clientes, Cubículos,
Alquileres y Facturas, más Salir. No hay menú de Tiempo: el reloj se gira desde otra
terminal:

```bash
make clock
make advance DAYS=2
make set-date DATE=2026-12-10
```

Si la app está abierta, percibe el cambio en la próxima iteración del menú: imprime
un `MSG-018` por cada día avanzado y aplica las transiciones de los alquileres día a
día, sin perder recordatorios.

### Recorrido de demostración

1. `make seed` escribe el fixture; el siguiente `make run` aplica tres clientes, tres
   cubículos y un alquiler `PENDIENTE` con factura (`hoy + 2` a `hoy + 4`) y descarta
   el fixture. El arranque siguiente vuelve a estar vacío.
2. Listar alquileres: aparece el alquiler sembrado con su factura `PAID`.
3. En otra terminal, `make advance DAYS=3` y presionar una opción en la app (el reloj
   se consulta en cada iteración del menú, no mientras está inactiva): el alquiler
   pasa a `VIGENTE`, se envían los avisos de entrega y retiro, y al pasar `hasta` se
   vuelve `VENCIDO` y libera los cubículos.
4. Cancelar un alquiler `PENDIENTE`: la factura pasa a `REFUNDED`; cancelar uno
   `VIGENTE` no reintegra.
5. `make logs` para ver el historial de acciones y avisos.

## Reglas principales

- Un alquiler tiene un cliente, al menos un cubículo y una dirección de entrega.
- La ventana pendiente es de hasta 5 días antes de `desde`; el período vigente es de
  hasta 30 días inclusivos y se factura completo al crear.
- La disponibilidad es binaria: un alquiler activo compromete sus cubículos sin
  importar las fechas.
- La factura es 1:1, `PAID` al crear y congela período, cubículos y total. Solo
  cambia a `REFUNDED` si se cancela antes de `desde`.
- Los avisos (`InvoiceNotice`, `DeliveryReminder`, `PickupReminder`, `ExpiryNotice`,
  `CancellationNotice`) se envían una sola vez por alquiler.
- Las bajas son lógicas y el historial de alquileres terminales sigue visible.

## Documentación

| Documento | Contenido |
|-----------|-----------|
| `docs/idea.md` | Idea original y decisiones de diseño. |
| `docs/registro-necesidades.md` | Requisitos funcionales (`RN`) y no funcionales (`RNF`). |
| `docs/reglas-de-negocio.md` | Reglas (`BR`) y dónde se hacen cumplir. |
| `docs/criterios-de-aceptacion.md` | Criterios `Dado/Cuando/Entonces` (`AC`). |
| `docs/especificacion-funcional.md` | Menú, contratos, catálogo `MSG-###` y formatos. |
| `docs/glosario-de-dominio.md` | Vocabulario del dominio y del diseño. |
| `docs/adr/` | Decisiones de arquitectura; `ADR-0006` reemplaza `ADR-0005` y `ADR-0008` reemplaza `ADR-0007`. |
| `docs/diagrams/` | Diagramas PlantUML y sus `.svg`; ver `docs/diagrams/README.md` para el criterio, el índice y la trazabilidad de clases. |

## Pruebas

```bash
make test
make test-filter FILTER=AppTest
```

Las pruebas cubren dominio, aplicación, adaptadores e integración de consola. Cada
caso aparece como una entrada independiente en CTest. Las aserciones usan códigos
`MSG-###` estables, no el texto en español. Los tests inyectan `DateSource` y
`SimulatedClock`, así que nunca duermen ni dependen de la fecha real del sistema.
