# Examen Final 2026-11-26 — Alquiler de cubículos químicos

> Algoritmos y Estructuras de Datos II — Unidad 08. Fecha: 2026-11-26.

Aplicación de consola (CLI de menú interactivo) para gestionar el alquiler de
cubículos sanitarios portátiles de QBIGOTec: clientes, cubículos, alquileres con
factura, avisos por WhatsApp/Facebook/Instagram y un reloj simulado que hace avanzar
los alquileres por su ciclo de vida.

## Stack y dependencias

- C++17, `g++`, STL únicamente.
- `CMake` genera el build; `Make` orquesta; `GoogleTest 1.18` (instalado a nivel
  sistema, `find_package(GTest REQUIRED)`) prueba; `CTest` ejecuta.
- Persistencia **en memoria**: los únicos archivos son los logs de ejecución.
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
CMakeLists.txt            # configuración del build (CMake)
Makefile                  # task runner (targets abajo)
include/*.hpp             # dominio, puertos, servicios, adaptadores y consola
src/*.cpp                 # implementación
tests/*.cpp               # pruebas GoogleTest
docs/                     # idea, requisitos, reglas, criterios, ADR y diagramas
build/                    # artefactos de build (gitignorado)
logs/                     # salida de ejecución (gitignorado)
```

## Targets de `make`

| Target | Descripción |
|--------|-------------|
| `build` | Configura con CMake y compila (`Debug`, `-Wall -Wextra -Wpedantic`). |
| `run` | Ejecuta la app (`build/qbgotec`). |
| `test` | Compila y corre las pruebas con CTest. No necesita contenedores. |
| `coverage` | Compila con `--coverage` y mide líneas de `src/` con `gcovr` (umbral 80 %, excluye `main.cpp`). |
| `clean` | Borra `build/` y `build-coverage/`. |

## Uso

```bash
make run
```

El menú principal muestra la fecha simulada y cinco secciones:

1. **Clientes** — alta, listado, edición y baja lógica. Cada cliente tiene un
   `Contact` preferido (canal + dato validado).
2. **Cubículos** — alta, listado, edición y baja lógica. Cada cubículo tiene código
   único y tarifa diaria.
3. **Alquileres** — alta con factura, listado, edición de dirección y cancelación.
   El alta valida fechas, topes, disponibilidad y dirección; reserva los cubículos y
   emite la factura en una sola operación.
4. **Facturas** — listado y detalle en modo lectura.
5. **Tiempo** — activar/desactivar el timer (1 segundo real = 1 día simulado) y
   consultar su estado. No hay avance manual: el tiempo solo corre con el timer.

### Recorrido de demostración

1. Alta de un cliente y de dos cubículos.
2. Alta de un alquiler con `desde = hoy + 3` y `hasta = hoy + 5`.
3. Listar alquileres: aparece `PENDIENTE` con su factura `PAID`.
4. Activar el timer y esperar: el alquiler pasa a `VIGENTE`, se envían los avisos de
   entrega y retiro, y al pasar `hasta` pasa a `VENCIDO` y libera los cubículos.
5. Cancelar un alquiler `PENDIENTE`: la factura pasa a `REFUNDED`; cancelar uno
   `VIGENTE` no reintegra.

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
| `docs/adr/` | Decisiones de arquitectura. |
| `docs/diagrams/` | Diagramas PlantUML y sus `.svg`. |

## Pruebas

```bash
make test
```

Las pruebas cubren tres capas: dominio (`Date`, `Money`, `Contact`, `Client`,
`PortableRestroom`, `Invoice`, `Rental`), servicios (`ClientService`,
`RestroomService`, `RentalService`, `InvoiceService`, `Scheduler`) e integración de
consola (`App` con `istringstream`/`ostringstream`). Las aserciones usan códigos
`MSG-###` estables, no el texto en español.
