# Diagramas de clases

Los diagramas de clases se organizan por **capa arquitectónica**, no en un único
lienzo. Cada archivo responde a una pregunta distinta y se mantiene entre 7 y 15
clases; las clases que participan en más de una vista se repiten a propósito.

## Criterio

- **Vista general**: la abstracción grande y el sentido de las dependencias entre
  capas. Se eliden miembros y clases secundarias.
- **Dominio**: entidades, value objects, enums y reglas de estado.
- **Puertos**: contratos de salida y estructuras de siembra.
- **Aplicación**: servicios y los puertos que consumen.
- **Adaptadores**: implementaciones concretas, separadas en mensajería/logging y
  persistencia/reloj.
- **Composición**: entrada (`App`, CLIs) y cableado de `System`.

Las funciones libres (`makeDemoFixture`, `systemToday`, `messageText`, `trim`,
`split`, etc.) no son clases y quedan fuera de estos diagramas.

## Índice

| Archivo | Propósito | Clases |
|---|---|---|
| `clases-vista-general.puml` | Vista general de la arquitectura hexagonal. | 15 |
| `clases-dominio.puml` | Modelo de dominio: entidades, VO, enums y estados. | 15 |
| `clases-puertos.puml` | Contratos de salida y estructuras de siembra. | 14 |
| `clases-aplicacion.puml` | Servicios de aplicación y puertos que consumen. | 14 |
| `clases-adaptadores-mensajeria.puml` | Canales, decorador de logging, factory y logger. | 8 |
| `clases-adaptadores-persistencia-reloj.puml` | Repositorios en memoria, archivo y reloj. | 14 |
| `clases-composicion.puml` | Entrada, CLIs y composición de `System`. | 15 |

Cada `.puml` tiene su `.svg` renderizado y versionado.

## Trazabilidad

| Clase | Diagrama(s) |
|---|---|
| `Client` | `clases-dominio`, `clases-vista-general` |
| `Contact` | `clases-dominio` |
| `Channel` | `clases-dominio` |
| `PortableRestroom` | `clases-dominio`, `clases-vista-general` |
| `RestroomState` | `clases-dominio` |
| `Rental` | `clases-dominio`, `clases-vista-general` |
| `RentalStatus` | `clases-dominio` |
| `Invoice` | `clases-dominio`, `clases-vista-general` |
| `InvoiceStatus` | `clases-dominio` |
| `Date` | `clases-dominio` |
| `Money` | `clases-dominio` |
| `Notification` | `clases-dominio` |
| `NotificationEvent` | `clases-dominio` |
| `DomainError` | `clases-dominio` |
| `Message` | `clases-dominio`, `clases-puertos`, `clases-adaptadores-mensajeria`, `clases-vista-general` |
| `MessageFactory` | `clases-puertos`, `clases-aplicacion`, `clases-adaptadores-mensajeria` |
| `Clock` | `clases-puertos`, `clases-aplicacion`, `clases-adaptadores-mensajeria`, `clases-adaptadores-persistencia-reloj`, `clases-vista-general` |
| `DateSource` | `clases-puertos`, `clases-adaptadores-persistencia-reloj` |
| `Logger` | `clases-puertos`, `clases-aplicacion`, `clases-adaptadores-mensajeria`, `clases-composicion`, `clases-vista-general` |
| `ClientRepository` | `clases-puertos`, `clases-aplicacion`, `clases-adaptadores-persistencia-reloj`, `clases-vista-general` |
| `RestroomRepository` | `clases-puertos`, `clases-aplicacion`, `clases-adaptadores-persistencia-reloj` |
| `RentalRepository` | `clases-puertos`, `clases-aplicacion`, `clases-adaptadores-persistencia-reloj` |
| `InvoiceRepository` | `clases-puertos`, `clases-aplicacion`, `clases-adaptadores-persistencia-reloj` |
| `SeedStore` | `clases-puertos`, `clases-adaptadores-persistencia-reloj`, `clases-composicion` |
| `ClientSpec` | `clases-puertos` |
| `RestroomSpec` | `clases-puertos` |
| `RentalSpec` | `clases-puertos` |
| `DemoFixture` | `clases-puertos`, `clases-aplicacion` |
| `ClientService` | `clases-aplicacion`, `clases-composicion`, `clases-vista-general` |
| `RestroomService` | `clases-aplicacion`, `clases-composicion`, `clases-vista-general` |
| `RentalService` | `clases-aplicacion`, `clases-composicion`, `clases-vista-general` |
| `InvoiceService` | `clases-aplicacion`, `clases-composicion`, `clases-vista-general` |
| `Scheduler` | `clases-aplicacion`, `clases-composicion`, `clases-vista-general` |
| `Seeder` | `clases-aplicacion` |
| `App` | `clases-composicion`, `clases-vista-general` |
| `ConsoleChannel` | `clases-adaptadores-mensajeria`, `clases-composicion` |
| `LoggingMessage` | `clases-adaptadores-mensajeria`, `clases-composicion` |
| `ChannelMessageFactory` | `clases-adaptadores-mensajeria` |
| `ClockCli` | `clases-composicion` |
| `FileDate` | `clases-adaptadores-persistencia-reloj`, `clases-composicion` |
| `FileLogger` | `clases-adaptadores-mensajeria` |
| `InMemoryClientRepository` | `clases-adaptadores-persistencia-reloj` |
| `InMemoryRestroomRepository` | `clases-adaptadores-persistencia-reloj` |
| `InMemoryRentalRepository` | `clases-adaptadores-persistencia-reloj` |
| `InMemoryInvoiceRepository` | `clases-adaptadores-persistencia-reloj` |
| `SimulatedClock` | `clases-adaptadores-persistencia-reloj`, `clases-composicion` |
| `FileSeedStore` | `clases-adaptadores-persistencia-reloj` |
| `SeedCli` | `clases-composicion` |
| `System` | `clases-composicion`, `clases-vista-general` |

## Convenciones

- **Tamaño**: 7 a 15 clases por diagrama.
- **Herencia / realización**: interfaz arriba, implementación abajo
  (`.up.|>` en los diagramas de adaptadores).
- **Asociaciones / dependencias**: flujo izquierda a derecha en los diagramas
  de capa; `-->` para asociaciones y `..>` para dependencias.
- **Composición / agregación**: `*--` y `o--` con multiplicidades.
- **Cohesión**: paquetes por capa y orden de declaración para mantener juntos los
  clusters acoplados.
- **Elisión UML**: se ocultan getters, setters, operadores, helpers privados y
  miembros que no aportan a la pregunta del diagrama. Las entidades muestran
  identidad, estado y operaciones que sostienen invariantes; los puertos muestran
  solo su contrato; los adaptadores, solo lo que los distingue.
- **Estereotipos**: `<<entidad>>`, `<<VO>>`, `<<enum>>`, `<<puerto>>`,
  `<<adaptador>>`, `<<servicio>>`, `<<excepción>>`.

## Render

```bash
plantuml -checkonly docs/diagrams/clases-*.puml
plantuml -tsvg docs/diagrams/clases-*.puml
```

El proyecto versiona los `.svg`; no se generan en tiempo de ejecución.
