# ADR-0008 — Siembra bajo demanda desde una CLI de desarrollo

- **Estado:** aceptada — reemplaza `ADR-0007`
- **Fecha:** 2026-11-29
- **Relacionada:** `ADR-0006` (fecha compartida), `ADR-0007` (supersedida)

## Contexto

`ADR-0007` hacía que `App` sembrara datos automáticamente en cada arranque. Eso
impide demostrar el sistema vacío y mezcla la siembra con el ciclo de vida de la app.
Además, los repositorios viven en memoria: una herramienta externa no puede modificar
el estado de un proceso que ya está corriendo.

La siembra es una tarea de desarrollo, no una operación del negocio: debe poder
dispararse desde el task runner o una CLI, y debe tener un camino natural hacia una
persistencia SQL futura.

## Decisión

- La definición de los datos es un `DemoFixture` puro en `ports/SeedStore.hpp`:
  clientes, cubículos y un alquiler con desplazamientos de días relativos
  (`+2`/`+4`) a la fecha simulada.
- `SeedStore` es el puerto que separa al productor del consumidor:
  - `qbgotec-seed write` (target `make seed`) guarda el fixture en
    `runtime/seed.fixture` mediante `FileSeedStore`.
  - `App`, al arrancar, consulta el store; si hay un fixture pendiente lo aplica con
    `Seeder` a través de los servicios y luego lo **consume** (una sola vez).
- `qbgotec-seed show` y `clear` (target `make unseed`) inspeccionan y descartan el
  fixture. Sin fixture pendiente, `make run` abre con los repositorios vacíos.
- `runtime/seed.fixture` es una entrada de development, no persistencia del dominio;
  comparte `runtime/` con `runtime/fecha.txt` y se borra con `make clean`.
- Un fixture inválido se rechaza con `MSG-050`.
- Los tests inyectan el fixture con `App::seedFrom` y usan store en directorios
  temporales; nunca escriben en `runtime/` del proyecto.

## Alternativas descartadas

**Sembrar siempre al arrancar (`ADR-0007`).** No permite mostrar el sistema vacío y
hace de la siembra un efecto oculto del constructor.

**`make seed` como `qbgotec --seed`.** El seeder no sería una herramienta independiente
y no dejaría una señal que otro proceso pueda consumir.

**Un archivo que solo marque "sembrar".** El dato seguiría vivo en el código de la
app y el seeder no produciría nada; con SQL futura habría que reescribir el consumo.

## Consecuencias

- Para ver la demo: `make seed` y después `make run`. El siguiente `make run` vuelve a
  estar vacío; hay que repetir `make seed` para otra sesión sembrada.
- La siembra pasa por los servicios, así que respeta las validaciones y deja sus
  eventos en `logs/acciones.log` y `logs/mensajes.log`.
- **Camino a SQL:** el seeder pasa a escribir en la base con un `SqlSeedStore` y se
  elimina la lectura de fixture en `App`; los repositorios de la app pasarán a leer la
  base. Ni `Seeder`, ni el dominio, ni los servicios cambian.
