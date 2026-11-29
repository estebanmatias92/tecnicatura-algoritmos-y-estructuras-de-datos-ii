# ADR-0004 — Errores de dominio con códigos `MSG-###`

- **Estado:** aceptada
- **Fecha:** 2026-11-28
- **Relacionada:** `ADR-0003` (avisos)

## Contexto

Las operaciones inválidas son parte del examen: cancelar un alquiler `VENCIDO`,
agregar un cubículo reservado, dar de baja un cliente con alquileres activos,
superar los topes de duración. Las pruebas de consola necesitan una señal estable
que no dependa del texto en español, y el tick debe ser idempotente.

## Decisión

- El dominio rechaza con `DomainError`, una excepción que lleva un código
  `MSG-###`.
- El catálogo de mensajes traduce el código a la línea que ve el operador; los
  tests asertan sobre el código como subcadena, no sobre el texto.
- El tick es idempotente: los alquileres terminales se omiten sin excepción y los
  avisos ya enviados no se repiten.
- Las validaciones de creación (fechas, topes, disponibilidad, duplicados) lanzan
  `DomainError` antes de crear la factura; no queda un alquiler a medio crear.

## Alternativas descartadas

**Result/expected o códigos de error devueltos.** Descartada: obliga a cada llamador
a ramificar y el dominio puede quedar con valores inválidos representables.

**Ignorar silenciosamente las operaciones inválidas.** Descartada: el operador no
sabría por qué no pasó nada y los tests no tendrían señal.

**Texto en español como contrato de prueba.** Descartada: un refactoring de
redacción rompería los tests; el código `MSG-###` es el identificador estable.

## Consecuencias

- La consola captura `DomainError` y muestra el mensaje del catálogo; el dominio no
  conoce la consola.
- Las pruebas de servicio y de consola comparten los mismos códigos.
- El tick puede repetirse sin efectos duplicados, lo que simplifica el timer y los
  saltos de fecha.
