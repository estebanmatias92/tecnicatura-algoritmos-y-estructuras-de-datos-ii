# Idea — Alquiler de cubículos químicos QBIGOTec

> Algoritmos y Estructuras de Datos II · Unidad 08 · Examen Final · 2026-11-26

> **Nota de alcance (2026-11-28):** este documento es la idea original. El alcance
> vigente está en `docs/adr/0001-alcance-facturacion-y-avisos.md`: se agregaron
> facturación al crear, dirección de entrega y avisos de entrega y retiro. Donde este
> texto dice "el aviso se dispara al vencimiento, no al crear", vale el ADR.
> **Nota (2026-11-29):** el tiempo ya no se controla con el timer del submenú:
> `ADR-0006` lo reemplaza por `runtime/fecha.txt` y la CLI `qbgotec-clock`; `ADR-0008`
> hace la siembra un paso manual con fixture. `ADR-0005` y `ADR-0007` quedan supersedidas.


## El caso, en una frase

GOTec quiere una app de consola para pedir alquileres de cubículos químicos:
cargar clientes, cubículos y alquileres, mostrar los alquileres y avisar por
WhatsApp, Facebook o Instagram cuando un alquiler vence. A eso le sumamos la
cancelación, que es una regla común de este tipo de alquileres.

## Lo que el texto mezcla

- **La disponibilidad.** Hay un parque limitado de cubículos. Cada alquiler
  compromete uno o más, y el sistema debe saber cuáles están libres y cuáles
  reservados, además de poder listar alquileres con datos del cliente y de los
  baños. El problema es de estado e invariantes.
- **El aviso.** Al vencerse el alquiler —y también al cancelarse, por decisión
  nuestra— hay que mandar un mensaje por tres canales distintos, y el enunciado
  exige polimorfismo por comportamiento. El problema es de diseño: decide quién
  depende de quién.
- **El tiempo.** Todas las reglas anteriores hablan de fechas: un alquiler se
  pide para un período, se vence y se libera. Si la fecha la toma el sistema
  operativo, no hay forma de probar esas reglas en diez minutos.

Conviene separarlos. El eje de esta idea es la dirección de las dependencias:
tanto el canal de avisos como el reloj son cosas que el dominio **consume** y
que nosotros proveemos. Si cualquiera de los dos se decidiera adentro —un
`if` con los canales, un `DateTime.Now()` suelto— la dependencia apuntaría al
revés de lo que pide el final.

## Lo que el dominio dice que existe

Las tres entidades:

- **Cliente** (`Client`) — sus datos son el origen de la solicitud y el
  destino del aviso. No opera la app: aparece como datos dentro del alquiler
  y en el listado.
- **Cubículo** (`PortableRestroom`) — el recurso escaso, una unidad de
  saneamiento portátil. El enunciado lo llama también "baño"; acá se fija un
  solo nombre para el modelo y la duda sobre si son dos conceptos queda
  registrada al final.
- **Alquiler** (`Rental`) — une al cliente con uno o más cubículos y con un
  período (`desde` / `hasta`). El período da sentido al vencimiento; el estado
  cuenta la historia del alquiler. Es la pieza central del dominio.

Los tres puertos, que no son entidades sino dependencias que inyectamos:

- **Mensaje** (`Message`) — un único método `Mensaje(contenido)` con tres
  implementaciones mock (WhatsApp, Facebook e Instagram). Es un **canal**, no
  un tipo de mensaje: el contenido lo decide el alquiler según la transición.
- **Reloj** (`Clock`) — un único método `hoy()`. Es la fuente de tiempo del
  dominio; la implementación demo la provee el módulo scheduler.
- **Registro** (`Logger`) — un método `registrar(evento)`. Es la salida de
  observabilidad; la implementación demo escribe en los archivos de logs.

Convención de nombres: `Client`, `PortableRestroom`, `Rental`, `Message`,
`Clock` y `Logger`. «Cubículo» y «baño» son la misma unidad en el enunciado;
en el modelo se usa siempre `PortableRestroom`.

La consola con menú es el envoltorio, no parte del dominio: "cargar", "mostrar",
"editar", "dar de baja", "cancelar" y "avanzar un día" son operaciones de ese
envoltorio sobre los objetos de arriba.

## Las reglas que se leen en el texto

- Todo alquiler tiene un cliente y al menos un cubículo.
- Un cubículo no puede estar disponible y reservado al mismo tiempo: un alta
  no puede tomar cubículos ya reservados.
- El listado de alquileres muestra datos de los clientes y de los baños
  alquilados, no solo sus identificadores.
- Los tres tipos —clientes, cubículos y alquileres— se pueden dar de alta
  desde la app. Sin persistencia, solo existen mientras la app está corriendo.
- El aviso se dispara al vencimiento, no al crear ni al listar el alquiler;
  al cancelar también, por decisión nuestra.
- El aviso pasa por el comportamiento polimórfico: el alquiler consume la
  interfaz, nunca un canal concreto.
- En el alta, `desde >= hoy && desde < hasta`: un alquiler no se vende para el
  pasado ni con fechas invertidas. Decisión nuestra, no está en el PDF.

## Los estados que se acoplan

El cubículo responde a la pregunta _qué puedo ofrecer_:

```text
DISPONIBLE ──reservar──► RESERVADO ──liberar──► DISPONIBLE
```

El alquiler responde a la pregunta _qué le pasa a lo que ya vendí_:

```text
PENDIENTE ──► VIGENTE ──► VENCIDO
    │            │
    └────────────┴──► CANCELADO
```

`PENDIENTE` es la reserva con inicio aún no llegado: lo creamos con
`desde > hoy` y se vuelve `VIGENTE` cuando el reloj alcanza `desde`. La regla
de alta `desde >= hoy` hace que un alquiler que arranca hoy nazca directamente
`VIGENTE`, y que ninguno nazca vencido. `cancelar()` solo vale desde
`PENDIENTE` o `VIGENTE`: `VENCIDO` y `CANCELADO` son terminales.

Los dos grupos de estados acoplan ambos diagramas:

- **Activos** — `PENDIENTE` y `VIGENTE`: sus cubículos están `RESERVADOS`.
- **Terminales** — `VENCIDO` y `CANCELADO`: sus cubículos vuelven a
  `DISPONIBLES`.

Al salir de un estado activo, el alquiler libera sus cubículos con un mismo
método interno. Quien conoce los cubículos es el alquiler, no el menú, así que
la regla no se duplica. Las dos salidas terminales avisan por `Message`:
`vencer()` manda "tu alquiler venció…" y `cancelar()` manda "tu alquiler fue
cancelado…", para que el cliente tenga confirmación de la reversión. Un único
`avisoEnviado` impide duplicados.

## CRUD del dominio

Las tres entidades se pueden crear, consultar, editar y dar de baja. El CRUD
completo es extensión nuestra: el enunciado solo pide "cargar" y "mostrar".
Las bajas son siempre **lógicas**, también si mañana aparece una base de datos:
se marca la entidad como dada de baja, nunca se borra el objeto ni la fila.

- **`Client`** — alta y listado; update de datos. Baja lógica solo si no tiene
  alquileres en estados activos (`PENDIENTE`/`VIGENTE`). Los alquileres
  terminales quedan como historial y siguen mostrando sus datos.
- **`PortableRestroom`** — alta y listado; update de datos, nunca del estado,
  que se deriva de los alquileres. Baja lógica solo si no está `RESERVADO` por
  un alquiler activo.
- **`Rental`** — alta y listado; su delete es `cancelar()`, que no elimina el
  objeto sino que lo lleva a `CANCELADO`, libera los cubículos, avisa al cliente
  y conserva el registro. El update se limita a:
  - **cantidad de cubículos**: la cantidad se deriva de la colección. Agregar
    exige que el cubículo esté disponible y lo marca reservado; quitar lo
    libera y nunca deja el alquiler en cero;
  - **`hasta`**: adelantar o retrasar en estados activos; si la nueva fecha ya
    pasó, el efecto lo aplica el próximo tick del reloj;
  - **`desde`**: solo en `PENDIENTE`, porque en `VIGENTE` el inicio ya ocurrió;
  - siempre `desde < hasta` y solo en estados activos: las salidas terminales
    no se editan.

El `status` nunca se edita directamente: cambia por transiciones del dominio
(`vencer()`, `cancelar()`, tick del reloj). Editar vuelve al menú, pero ya no
como hack para simular el tiempo: el tiempo lo mueve el `scheduler`. La edición
cambia datos; la próxima pasada del reloj aplica las transiciones.

## El tiempo como dependencia

El dominio nunca consulta la hora del sistema operativo: le pregunta a
`Clock.hoy()`. La implementación de la demo es `SimulatedClock`, una fecha
propia que avanza con `avanzarUnDia()` (o `avanzarDias(n)`). El módulo
`scheduler` es el envoltorio que dispara esos avances; puede hacerlo paso a
paso desde el menú o con un timer que haga 1 segundo = 1 día. En los dos casos
el dominio recibe lo mismo: un nuevo valor de `hoy()`.

En cada tick, un service recorre los alquileres y aplica:

```text
si PENDIENTE y desde <= hoy  →  VIGENTE          (sin aviso)
si VIGENTE   y hasta <  hoy  →  VENCIDO          (aviso + liberación)
```

Esto permite implementar las BR reales sin depender del reloj del sistema:

1. Alta de clientes y cubículos; alta de un alquiler con `desde = hoy + 2`,
   `hasta = hoy + 5` → `PENDIENTE`, cubículos reservados.
2. `avanzarUnDia()` dos veces → `VIGENTE`, sin aviso.
3. Cuatro días más → `VENCIDO`, aviso por `Message` y cubículos libres.
4. Listar en cada paso para ver el cambio; opcionalmente cancelar otro
   alquiler antes de que venza para ver la otra salida terminal.
5. Si se edita el período desde el menú, el listado muestra el dato nuevo de
   inmediato, pero el estado recién cambia en el próximo tick.

Los casos límite aparecen solos y son los interesantes:

- **Solapamiento:** un segundo alquiler que pide cubículos reservados se
  rechaza en el alta.
- **Saltos largos:** si un tick cruza `desde` y `hasta`, se aplican las dos
  transiciones seguidas con un solo aviso.
- **Varios vencimientos en el mismo tick:** cada alquiler avisa por su cuenta;
  `avisoEnviado` evita repetirlos.
- **Cancelación en el día límite:** el tick se corre primero; si ya venció, la
  cancelación se rechaza porque el estado es terminal.
- **Ticks repetidos:** la reconciliación es idempotente.

## Observabilidad

La consola muestra que el mensaje se envió; además queremos evidencia
persistente. Hay dos archivos, con append y una línea por evento:

- `logs/acciones.log`: altas, updates (qué campo cambió), bajas lógicas,
  cancelaciones, cada tick con su fecha simulada y las transiciones de estado.
  Lo escribe el service a través de `Logger`.
- `logs/mensajes.log`: fecha simulada, destinatario, canal y contenido de cada
  aviso.

Las fechas salen de `Clock.hoy()`, no del sistema operativo: el log cuenta la
historia del dominio y debe usar el mismo tiempo que el dominio.

Para el log de mensajes no se toca ningún mock: se agrega `LoggingMessage`, un
decorador que implementa `Message`, envuelve al canal concreto, delega
`Mensaje(contenido)` y registra el evento. Los tres mocks siguen teniendo un
único método polimórfico y el código de logging no se triplica. Es Open/Closed:
`Rental` y el contrato `Message` quedan intactos. El `avisoEnviado` de `Rental`
impide que un mismo aviso se registre dos veces.

El dato "a quién" necesita una definición de contacto en `Client`: id y nombre
alcanzan para la demo; teléfono o usuario por canal queda para el grilling.
`logs/` va en `.gitignore`.

## La dirección de la dependencia

Acá está la restricción de diseño del final, ahora con tres puertos:

```text
   Alquiler ──usa──► ┌──────────────────────┐
                     │  «Message»           │◄── WhatsApp / Facebook / Instagram
                     │  Mensaje(contenido)  │    (mocks)
                     └──────────────────────┘

   Service  ──usa──► ┌──────────────────────┐
                     │   «Clock»            │◄── SimulatedClock (scheduler)
                     │   hoy()              │    avanzarUnDia()
                     └──────────────────────┘

   Service  ──usa──► ┌──────────────────────┐
                     │   «Logger»           │◄── FileLogger (logs/*.log)
                     │   registrar(evento)  │
                     └──────────────────────┘
```

`LoggingMessage` no suma una flecha: implementa `Message` y se inyecta en
lugar del canal, así que el alquiler sigue viendo la misma interfaz.

Las flechas apuntan hacia las abstracciones; las implementaciones concretas
también dependen de ellas y las abstracciones no conocen a nadie. Cambiar de
canal, de reloj o de salida de logs es cambiar qué implementación se inyecta.
Ninguna de esas cosas toca el dominio.

Esto es lo que después va a pedir la consigna de Arquitectura Limpia y de
dependencias excesivas. El menú debe limitarse a cargar, listar, editar, dar de
baja, cancelar y pedir el avance del día; si decidiera qué canal usar o qué
fecha es "hoy", las dependencias se le escaparían al alquiler. Esta idea solo fija la dirección:
cómo se implementa en código es parte del UML y del programa, no de acá.

## Estrategia de pruebas

TDD no está en las consignas escritas del final, pero el patrón del curso —
visible en el parcial-02— hace probable que se pida mostrar tests en el Meet.
Es preparación para esa instancia, no una respuesta a las consignas del PDF.
Tres capas, con `App(std::istream&, std::ostream&)` como borde estable:

| Capa | Qué se prueba | Aislamiento |
|---|---|---|
| Unitaria de dominio | `Client`, `PortableRestroom`, `Rental`, período, FSM, `avisoEnviado`, bajas | `Clock` falso con fecha fija |
| Unitaria de servicio | alta, update, tick, cancelación, solapamientos | repos en memoria + spy de `Message` y `Logger` |
| Integración de consola | guion de teclas: alta → listar → avanzar día → listar → vencer → ver aviso → cancelar → baja | `istringstream`/`ostringstream`, sin DB |

Los tests escriben el guion en `istringstream` y leen `ostringstream`: nunca
toman `stdin`. Las aserciones son sobre códigos `MSG-###` de un catálogo, como
subcadenas, no sobre texto en español; así un refactoring no cambia
expectativas y el código sigue sin comentarios.

Los tres puertos son los que hacen esto posible: el `Clock` falso fija "hoy",
los spies de `Message` y `Logger` verifican el aviso y el registro, y
`LoggingMessage` se prueba por composición sin tocar los mocks. No hay capa de
MariaDB porque la persistencia es en memoria; la integración es solo de
consola. `make test` corre sin contenedores; la cobertura con `gcov` es
opcional, con el umbral del parcial-02 como referencia.

## Decisiones que cerramos

Las que no están en el enunciado se marcan como decisión nuestra.

- **¿"Cubículo" y "baño"?** Un solo recurso: `PortableRestroom`. Convención de
  nombres; el texto usa las dos palabras para lo mismo.
- **¿Mezclar tipos de cubículos en un alquiler?** No. Decisión nuestra: el
  enunciado no introduce categorías, precios ni variantes.
- **¿Arquitectura?** Hexagonal, de puertos y adaptadores: entidades puras,
  service de aplicación, consola como adaptador de entrada y `Message`,
  `Clock` y `Logger` como puertos de salida. Decisión nuestra; es el material
  para la consigna de Arquitectura Limpia.
- **¿S.O.L.I.D. y GRASP?** DIP en los tres puertos, OCP en `LoggingMessage` y
  SRP entre entidades y service; Information Expert (`Rental` libera sus
  cubículos), Low Coupling por inyección y Controller en el service/`App`.
  Decisión nuestra; material para la consigna de dependencias excesivas.
- **¿Período?** Sí, `desde` / `hasta` en `Rental`, con `desde >= hoy &&
  desde < hasta` en el alta. Decisión nuestra: el texto solo dice que el
  alquiler "se vence".
- **¿Quién hace pasar el tiempo?** El `scheduler` con un `Clock` inyectado, sin
  verificación manual. Editar fechas es un update normal del dominio y no
  dispara transiciones; las aplica el reloj en el próximo tick. Decisión
  nuestra, para cumplir las BR reales en una demo corta.
- **¿Un aviso o reintentos?** Uno solo, con `avisoEnviado`. Decisión nuestra:
  el texto dice "mandar un Mensaje", en singular.
- **¿Se puede cancelar?** Sí: es el delete lógico de `Rental`. `CANCELADO` desde
  `PENDIENTE` o `VIGENTE`, libera los cubículos y avisa al cliente para
  confirmar la reversión. Regla de negocio que agregamos; el enunciado no la
  menciona.
- **¿CRUD completo?** Sí, para las tres entidades; extensión nuestra, porque el
  PDF solo pide cargar y mostrar. Todas las bajas son lógicas, también en SQL.
- **¿Logs?** Sí: un archivo de acciones y otro de mensajes, con fechas de
  `Clock`. Decisión nuestra; el PDF solo pide enviar el mensaje. El de mensajes
  se implementa con el decorador `LoggingMessage`, sin tocar los mocks ni el
  alquiler.
- **¿Persistencia?** Altas desde consola en memoria, sin base de datos. Los
  únicos archivos son los logs, que no son persistencia del dominio. Decisión
  nuestra.
- **¿Mocks o implementaciones reales?** Mocks, tal cual pide el enunciado; los
  tres puertos dejan la puerta abierta a adaptadores reales sin tocar el
  dominio.
- **¿Tests?** Sí, como preparación para el Meet: TDD con unitarias de dominio y
  servicio más integración de consola con streams. Decisión nuestra; el PDF no
  lo pide. El `Clock` y los spies de `Message`/`Logger` son los que permiten
  hacerlo sin tocar el dominio.
- **¿Diagramas?** Componentes, clases, secuencia de vencimiento por tick y
  secuencia de creación de alquiler (happy path + alternativa por fechas o
  disponibilidad). El PDF pide clases y una secuencia; los otros se suman como
  material de diseño y defensa.
