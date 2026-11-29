#include "MessageCatalog.hpp"

#include <unordered_map>

namespace qbgotec {

std::string messageText(const std::string& code) {
    static const std::unordered_map<std::string, std::string> catalog = {
        {"MSG-001", "Operación completada."},
        {"MSG-002", "Cliente registrado."},
        {"MSG-003", "Cliente actualizado."},
        {"MSG-004", "Cliente dado de baja."},
        {"MSG-005", "Cubículo registrado."},
        {"MSG-006", "Cubículo actualizado."},
        {"MSG-007", "Cubículo dado de baja."},
        {"MSG-010", "Alquiler registrado y facturado."},
        {"MSG-011", "Alquiler cancelado."},
        {"MSG-012", "Dirección del alquiler actualizada."},
        {"MSG-013", "Timer activado."},
        {"MSG-014", "Timer desactivado."},
        {"MSG-015", "El timer ya está activado."},
        {"MSG-016", "El timer ya está desactivado."},
        {"MSG-017", "Estado del timer:"},
        {"MSG-018", "Tick aplicado."},
        {"MSG-019", "Factura emitida."},
        {"MSG-020", "El nombre del cliente no puede estar vacío."},
        {"MSG-021", "El contacto no es válido para el canal elegido."},
        {"MSG-022", "El código del cubículo es obligatorio y debe ser único."},
        {"MSG-023", "La tarifa diaria debe ser mayor que cero."},
        {"MSG-024", "El cliente no existe o está dado de baja."},
        {"MSG-025", "El cubículo no existe o está dado de baja."},
        {"MSG-026", "El alquiler no existe."},
        {"MSG-027", "El alquiler debe tener al menos un cubículo."},
        {"MSG-028", "El alquiler no puede repetir cubículos."},
        {"MSG-029", "El cubículo no está disponible."},
        {"MSG-030", "La fecha de inicio no puede ser anterior a hoy."},
        {"MSG-031", "La fecha de inicio no puede superar los 5 días de anticipación."},
        {"MSG-032", "La fecha de fin debe ser posterior a la de inicio."},
        {"MSG-033", "El período no puede superar los 30 días."},
        {"MSG-034", "La dirección de entrega no puede estar vacía."},
        {"MSG-035", "No se puede dar de baja un cliente con alquileres activos."},
        {"MSG-036", "No se puede dar de baja un cubículo reservado."},
        {"MSG-037", "El alquiler ya está vencido o cancelado."},
        {"MSG-038", "Solo se puede editar la dirección de un alquiler activo."},
        {"MSG-039", "Opción inválida."},
        {"MSG-040", "Entrada inválida: se esperaba un número."},
        {"MSG-041", "La factura no existe."},
        {"MSG-042", "No hay clientes activos."},
        {"MSG-043", "No hay cubículos activos."},
        {"MSG-044", "No hay alquileres registrados."},
        {"MSG-045", "No hay facturas emitidas."},
        {"MSG-046", "El alquiler ya tiene una factura emitida."},
        {"MSG-049", "Fecha inválida: se esperaba YYYY-MM-DD."},
        {"MSG-060", "Aviso enviado."},
    };

    const auto found = catalog.find(code);
    return found == catalog.end() ? "Mensaje desconocido." : found->second;
}

}  // namespace qbgotec
