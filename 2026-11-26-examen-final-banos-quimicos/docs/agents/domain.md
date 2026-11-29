# Domain Docs

How the engineering skills should consume this project's domain documentation when
exploring the codebase.

Scope: this exam project (`2026-11-26-examen-final-banos-quimicos/`). The course repo
root has no shared domain docs.

## Before exploring, read these

- **`docs/idea.md`**: the current design brief and source of truth. It fixes the
  vocabulary: `Client`, `PortableRestroom`, `Rental`, `Message`, `Clock`, `Logger`.
  "Cubículo" and "baño" are the same resource → always `PortableRestroom`.
- **`docs/glosario-de-dominio.md`**: glossary, once created. This course uses Spanish
  filenames, not `GLOSSARY.md`.
- **`docs/registro-necesidades.md`**: functional (`RN-###`) and non-functional
  (`RNF-###`) requirements, plus the out-of-scope list.
- **`docs/reglas-de-negocio.md`**: business rules (`BR-###`), each traced to its
  `RN-###` and to where it is enforced.
- **`docs/criterios-de-aceptacion.md`**: Given/When/Then acceptance criteria
  (`AC-###`) per requirement.
- **`docs/adr/`**: read ADRs that touch the area you're about to work in.

If any of these files don't exist, **proceed silently**. Don't flag their absence;
don't suggest creating them upfront. The `/domain-modeling` skill (reached via
`/grill-with-docs` and `/improve-codebase-architecture`) creates them lazily when
terms or decisions actually get resolved.

## Use the glossary's vocabulary

When your output names a domain concept (in an issue title, a refactor proposal, a
hypothesis, a test name), use the term as defined in the glossary. Don't drift to
synonyms the glossary explicitly avoids.

If the concept you need isn't in the glossary yet, that's a signal: either you're
inventing language the project doesn't use (reconsider) or there's a real gap (note
it for `/domain-modeling`).

## Flag ADR conflicts

If your output contradicts an existing ADR, surface it explicitly rather than
silently overriding:

> _Contradicts ADR-0099 (event-sourced orders), but worth reopening because…_

## File structure

Single-context project (no `GLOSSARY-MAP.md`, no monorepo signals). Course
convention: Spanish filenames under `docs/`; sibling
`../2026-11-02-examen-parcial-02/docs/` is the reference. Code identifiers stay in
English, prose in Spanish.

```
2026-11-26-examen-final-banos-quimicos/
├── AGENTS.md
├── docs/
│   ├── idea.md
│   ├── glosario-de-dominio.md
│   ├── registro-necesidades.md
│   ├── reglas-de-negocio.md
│   ├── criterios-de-aceptacion.md
│   ├── especificacion-funcional.md
│   ├── adr/
│   ├── diagrams/*.puml|*.svg
│   └── agents/
├── include/
│   ├── domain/        # entidades y value objects
│   ├── ports/         # Clock, DateSource, Message, Logger, repositorios, MessageFactory
│   ├── application/   # servicios, Scheduler, Seeder
│   ├── adapters/      # App, ClockCli, canales, logs, reloj, repositorios en memoria
│   ├── composition/   # System
│   └── shared/        # MessageCatalog, Text
├── src/               # espejo de include/ + main.cpp y main_clock.cpp
└── tests/
    ├── domain/  application/  adapters/  integration/  support/
```
