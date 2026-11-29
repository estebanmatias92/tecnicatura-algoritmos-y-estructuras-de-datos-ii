# ADR-0003 — Canal de aviso por cliente y contrato `Notification`

- **Estado:** aceptada
- **Fecha:** 2026-11-28
- **Relacionada:** `ADR-0001` (avisos), `ADR-0004` (errores)

## Contexto

El enunciado pide polimorfismo con tres canales mock (WhatsApp, Facebook,
Instagram). El brief fijaba `Message::Mensaje(contenido)`, pero el log necesita
destinatario y canal, y el cliente es quien sabe por dónde y a qué dato avisarlo.
El grilling agregó cinco eventos de aviso, así que un solo `avisoEnviado` ya no
alcanza.

## Decisión

- El `Client` tiene un `Contact` preferido: un value object que encapsula el canal
  y el dato validado para ese canal (teléfono para WhatsApp, usuario para Facebook
  o Instagram). El par no puede desincronizarse.
- El servicio resuelve el `Contact` a una implementación concreta de `Message` al
  crear el alquiler y la inyecta en el `Rental`. Un cambio posterior del canal del
  cliente no afecta alquileres ya creados.
- El puerto se adapta a `Message::send(const Notification&)`, con
  `Notification { event, contact, body }`. El canal concreto solo entrega; el
  `LoggingMessage` decora y registra evento, destinatario, canal y contenido.
- Cada `Rental` guarda un `std::set<NotificationEvent>` con los avisos ya enviados;
  la reconciliación es idempotente y cada evento se emite una sola vez.
- `InvoiceService` emite el `InvoiceNotice`; el `Rental` emite entrega, retiro,
  vencimiento y cancelación. El menú no decide canal ni destinatario.

## Alternativas descartadas

**Un canal global inyectado en el arranque.** Descartada: el cliente ya tiene un
canal y un dato de contacto; ignorarlos obligaría a un menú que elige el canal, que
es justo lo que el brief prohíbe.

**`send(recipient, content)` sin value object.** Descartada: el evento quedaría
implícito en el texto y el log no podría separar evento, destinatario y cuerpo sin
parsear.

**Un `NotificationService` único para todos los avisos.** Descartada: diluye la
responsabilidad de la factura y la del ciclo de vida del alquiler; el
`InvoiceService` y el `Rental` ya tienen el contexto para componer su aviso.

**Un booleano `avisoEnviado`.** Descartada: con cinco eventos no distingue cuál se
envió y bloquea avisos legítimos posteriores.

## Consecuencias

- `Client` deja de ser solo datos: su `Contact` participa de la dirección de la
  dependencia, pero el `Client` no envía nada.
- El contrato del puerto difiere del texto literal del brief; se documenta como
  decisión, no como omisión.
- El log de mensajes se resuelve por composición (`LoggingMessage`) sin tocar los
  tres mocks.
- Los tests pueden usar un spy de `Message` y verificar `Notification.event` sin
  acoplarse al texto en español.
