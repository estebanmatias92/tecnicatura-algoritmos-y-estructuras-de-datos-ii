# Idea — Gestor de tickets para servicios de consorcio

> Algoritmos y Estructuras de Datos II · Unidad 08 · Simulación Final · 2026-11-19

## La consigna, en corto

> "Una empresa de Servicios de Consorcios nos convoca para desarrollar una app
> para manejar las solicitudes de trabajo pedidos por el cliente. La app será
> por consola a efectos académicos."

## Cómo la interpretamos

La consigna habla de _solicitudes de trabajo_. Nosotros las leemos como
**tickets**: algo que entra, se clasifica, se asigna, se ejecuta y se cierra.
La app es el tablero donde el operador de la empresa mueve esos tickets.

Antes de pensar en clases, capas o persistencia, conviene entender cómo se
mueve el dominio. Esa dinámica es la que después va a pedir un modelo.

## Las tres piezas

- **Ticket** — la solicitud de trabajo. Tiene identidad, `Status`, `Priority`,
  `Specialty` y un tiempo asociado. Es la pieza central: todo gira alrededor
  de él.
- **Client** — la persona que vive en una unidad del edificio y reporta el
  problema. No opera la app; es el origen del ticket. El edificio y la unidad
  viven como datos del `Client`, no como entidades separadas en esta primera
  lectura.
- **Technician** — el especialista a quien se le asigna el ticket. Tiene
  `Specialty`, `Availability` y `Shift`. Es el recurso escaso del sistema.

## Esquema conceptual

```text
┌───────────┐   opens    ┌────────────────┐  assigned to  ┌──────────────┐
│  Client   │ ─────────► │     Ticket     │ ◄──────────── │  Technician  │
│  (unit)   │            │ status         │               │ specialty    │
│           │            │ priority       │               │ shifts       │
└───────────┘            └────────────────┘               └──────────────┘
```

## La dinámica

1. El `Client` reporta un problema en su unidad.
2. El operador abre el `Ticket` y lo clasifica por `Specialty` y `Priority`.
3. Se asigna manualmente a un `Technician` disponible.
4. El `Technician` ejecuta el trabajo y el `Ticket` cambia de estado.
5. Al terminar, el `Ticket` se cierra y queda el historial.
6. El operador consulta tickets por estado, cliente o técnico.

## El estado como columna vertebral

El ticket no es un registro quieto: su estado cuenta la historia del trabajo.

```text
OPEN ──► ASSIGNED ──► IN_PROGRESS ──► RESOLVED
  │          │
  └──────────┴──────► CANCELLED
```

Las transiciones válidas son parte del dominio, no un detalle de la interfaz.
Un ticket no puede ejecutarse sin estar asignado ni resolverse sin haber
empezado.

## La asignación automática, más adelante

En esta versión se asigna a mano. La idea deja anotado qué tendría que mirar
una asignación automática: `Specialty`, `Availability`, `Shift` y `Workload`.
Esa combinación —quién puede hacerlo, quién puede hacerlo ahora y cuánto tiene
encima— es la parte interesante del problema y merece su propio diseño cuando
llegue el momento.

## Lo que esta idea todavía no decide

El modelo de clases, las capas, la persistencia y la interfaz. Tampoco decide
autenticación, notificaciones, presupuestos ni facturación. Todo eso viene
después de acordar cómo se mueve el dominio.

## Preguntas abiertas

- ¿Quién fija el `Shift`: el `Technician` o el operador?
- ¿Un `Ticket` puede reasignarse a otro `Technician`?
- ¿El `Client` confirma el cierre del ticket?
- ¿La `Priority` la define el `Client` o el operador?
