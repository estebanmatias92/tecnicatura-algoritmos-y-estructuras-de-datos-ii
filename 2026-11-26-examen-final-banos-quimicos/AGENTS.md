# AGENTS.md — Examen Final 2026-11-26 (Alquiler de cubículos químicos)

Scope: this directory only. It is the work root for the 2026-11-26 final exam of
*Algoritmos y Estructuras de Datos II*. Do not modify sibling practices unless
explicitly asked.

## State

- The project is scaffolded and green: `CMakeLists.txt`, `Makefile`, `include/`,
  `src/`, `tests/`, `docs/` and `.gitignore` exist; `make build && make test` passes
  (80 GoogleTest cases) and `make coverage` reports 84 % line coverage of `src/`.
  `logs/` and `build*/` are runtime output and gitignored.
- `docs/idea.md` is the original design brief, not the verbatim exam PDF. The current
  scope is superseded by `docs/adr/0001` (invoicing, delivery address, delivery and
  pickup notices) and `docs/adr/0005` (timer-only time advance). Keep unstated choices
  marked as "decisión nuestra" and ask before inventing requirements.

## Conventions

- Reference: `../2026-11-02-examen-parcial-02/` (its `AGENTS.md`, `CMakeLists.txt`,
  `Makefile`, `tests/`, and `docs/` layout). **Drop its MariaDB/Docker layer**:
  persistence here is in memory, and `make test` must need no containers.
- C++17, `g++`, STL only. CMake generates the build; GNU Make is the task runner with
  `build`, `run`, `test`, `coverage`, `clean`.
- GoogleTest 1.18 is installed system-wide: use `find_package(GTest REQUIRED)`.
  Never vendor or fetch it.
- Layout: `CMakeLists.txt`, `Makefile`, `include/*.hpp`, `src/*.cpp`, `tests/*.cpp`,
  `docs/`, build output in `build/`. Add a project `.gitignore` covering `build/`,
  objects/binaries, coverage artifacts, and `logs/`.
- Docs and UI text in Spanish; code identifiers in English. Commit messages follow
  the course's Spanish Conventional Commits, TDD order:
  `test(<scope>): add failing ...` → `feat(<scope>): ...` → `docs(readme): ...`.
- Diagram sources are `docs/diagrams/*.puml`; commit the rendered `.svg`.

## Domain vocabulary (fixed in `docs/idea.md`)

- Entities: `Client`, `PortableRestroom`, `Rental`.
- Ports: `Message` (`send(const Notification&)`), `Clock` (`today()`),
  `Logger` (`log(evento)`).
- "Cubículo" and "baño" are the same resource: always `PortableRestroom`.
- States: rental `PENDIENTE → VIGENTE → VENCIDO`, plus `CANCELADO`; restroom
  `DISPONIBLE ↔ RESERVADO`.

## Architecture constraints

- Hexagonal ports-and-adapters: `Rental` depends on the `Message` interface; the
  service depends on `Clock` and `Logger`. Never call the OS clock or instantiate a
  concrete channel inside the domain or the menu.
- The menu is an adapter: it only loads, lists, edits, deletes, cancels and requests
  the day advance. It must not decide the channel or "today".
- Logs go to `logs/acciones.log` and `logs/mensajes.log` through `Logger` and the
  `LoggingMessage` decorator (wrapping a concrete channel). Logs are runtime output,
  not persistence.

## Tests

- `App(std::istream&, std::ostream&)` is the stable edge. Tests write a script into
  an `istringstream` and assert on an `ostringstream`; they never read `stdin`.
- Assert on stable `MSG-###` catalog codes as substrings, not Spanish prose.
- Use `SimulatedClock` (fixed/advanced date) and spies for `Message`/`Logger`.
- Cover domain FSM/invariants, service operations (overlap, tick, cancellation), and
  console integration; no DB layer.

## Verify

- Baseline once scaffolded: `make build && make test`.
- Single test: `cd build && ctest -R <regex> --output-on-failure`, or run the test
  binary with `--gtest_filter=<Suite.Test>`.
- `make coverage` needs `nix-shell -p gcovr` (gcovr is not installed globally).
- Until the scaffolding exists, no build or test command can run.

## Agent skills

### Issue tracker

Issues live as local markdown under `.scratch/<feature>/` in this project. See `docs/agents/issue-tracker.md`.

### Triage labels

Defaults kept: `needs-triage`, `needs-info`, `ready-for-agent`, `ready-for-human`, `wontfix`. See `docs/agents/triage-labels.md`.

### Domain docs

Single-context — course-convention docs under `docs/` (`glosario-de-dominio.md`, `registro-necesidades.md`, `reglas-de-negocio.md`, `criterios-de-aceptacion.md`, `adr/`), plus `docs/idea.md` as the current brief. See `docs/agents/domain.md`.
