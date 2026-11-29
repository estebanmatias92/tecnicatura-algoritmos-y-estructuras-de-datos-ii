#include "App.hpp"

#include <chrono>
#include <stdexcept>
#include <utility>

#include "DomainError.hpp"
#include "MessageCatalog.hpp"
#include "SystemDate.hpp"
#include "Text.hpp"

namespace qbgotec {

App::App(std::istream& in, std::ostream& out)
    : ownedClock_(std::make_unique<SimulatedClock>(systemToday())),
      ownedActionLogger_(
          std::make_unique<FileLogger>("logs/acciones.log", *ownedClock_)),
      ownedMessageLogger_(
          std::make_unique<FileLogger>("logs/mensajes.log", *ownedClock_)),
      ownedSystem_(std::make_unique<System>(
          *ownedClock_, std::move(ownedActionLogger_),
          std::move(ownedMessageLogger_), out)),
      system_(ownedSystem_.get()),
      in_(in),
      out_(out),
      now_(defaultNow) {}

App::App(std::istream& in, std::ostream& out, System& system, NowFunction now)
    : system_(&system), in_(in), out_(out), now_(std::move(now)) {}

long long App::defaultNow() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

int App::run() {
    while (running_) {
        updateTimer();
        if (!running_) {
            break;
        }
        showMainMenu();
        try {
            const int option = readInt();
            if (!running_) {
                break;
            }
            handleMain(option);
        } catch (const DomainError& error) {
            printError(error.code());
        }
    }
    return 0;
}

void App::updateTimer() {
    const int days = system_->scheduler().update(now_());
    if (days > 0) {
        out_ << "MSG-018: " << messageText("MSG-018")
             << " Fecha simulada: " << system_->clock().today().toString()
             << '\n';
    }
}

void App::showMainMenu() {
    out_ << "\n=== QBIGOTec — Alquiler de cubículos ===\n";
    out_ << "Fecha simulada: " << system_->clock().today().toString() << '\n';
    out_ << "1. Clientes\n";
    out_ << "2. Cubículos\n";
    out_ << "3. Alquileres\n";
    out_ << "4. Facturas\n";
    out_ << "5. Tiempo\n";
    out_ << "0. Salir\n";
    out_ << "Opción: ";
}

void App::clientsMenu() {
    while (running_) {
        updateTimer();
        if (!running_) {
            return;
        }
        out_ << "\n--- Clientes ---\n";
        out_ << "1. Alta\n2. Listar\n3. Editar\n4. Baja lógica\n0. Volver\n";
        out_ << "Opción: ";
        try {
            const int option = readInt();
            if (!running_) {
                return;
            }
            if (option == 0) {
                return;
            }
            handleClientOption(option);
        } catch (const DomainError& error) {
            printError(error.code());
        }
    }
}

void App::restroomsMenu() {
    while (running_) {
        updateTimer();
        if (!running_) {
            return;
        }
        out_ << "\n--- Cubículos ---\n";
        out_ << "1. Alta\n2. Listar\n3. Editar\n4. Baja lógica\n0. Volver\n";
        out_ << "Opción: ";
        try {
            const int option = readInt();
            if (!running_) {
                return;
            }
            if (option == 0) {
                return;
            }
            handleRestroomOption(option);
        } catch (const DomainError& error) {
            printError(error.code());
        }
    }
}

void App::rentalsMenu() {
    while (running_) {
        updateTimer();
        if (!running_) {
            return;
        }
        out_ << "\n--- Alquileres ---\n";
        out_ << "1. Alta (emite factura)\n2. Listar\n3. Editar dirección\n";
        out_ << "4. Cancelar\n0. Volver\n";
        out_ << "Opción: ";
        try {
            const int option = readInt();
            if (!running_) {
                return;
            }
            if (option == 0) {
                return;
            }
            handleRentalOption(option);
        } catch (const DomainError& error) {
            printError(error.code());
        }
    }
}

void App::invoicesMenu() {
    while (running_) {
        updateTimer();
        if (!running_) {
            return;
        }
        out_ << "\n--- Facturas ---\n";
        out_ << "1. Listar\n2. Mostrar\n0. Volver\n";
        out_ << "Opción: ";
        try {
            const int option = readInt();
            if (!running_) {
                return;
            }
            if (option == 0) {
                return;
            }
            handleInvoiceOption(option);
        } catch (const DomainError& error) {
            printError(error.code());
        }
    }
}

void App::timeMenu() {
    while (running_) {
        updateTimer();
        if (!running_) {
            return;
        }
        out_ << "\n--- Tiempo ---\n";
        out_ << "1. Activar timer (1 segundo = 1 día)\n";
        out_ << "2. Desactivar timer\n";
        out_ << "3. Estado del timer\n";
        out_ << "0. Volver\n";
        out_ << "Opción: ";
        try {
            const int option = readInt();
            if (!running_) {
                return;
            }
            switch (option) {
                case 1:
                    if (system_->scheduler().enabled()) {
                        out_ << "MSG-015: " << messageText("MSG-015") << '\n';
                    } else {
                        system_->scheduler().setEnabled(true);
                        out_ << "MSG-013: " << messageText("MSG-013") << '\n';
                    }
                    break;
                case 2:
                    if (!system_->scheduler().enabled()) {
                        out_ << "MSG-016: " << messageText("MSG-016") << '\n';
                    } else {
                        system_->scheduler().setEnabled(false);
                        out_ << "MSG-014: " << messageText("MSG-014") << '\n';
                    }
                    break;
                case 3:
                    out_ << "MSG-017: " << messageText("MSG-017") << ' '
                         << (system_->scheduler().enabled() ? "ACTIVADO"
                                                            : "DESACTIVADO")
                         << '\n';
                    break;
                case 0:
                    return;
                default:
                    throw DomainError("MSG-039");
            }
        } catch (const DomainError& error) {
            printError(error.code());
        }
    }
}

void App::handleMain(int option) {
    switch (option) {
        case 1:
            clientsMenu();
            break;
        case 2:
            restroomsMenu();
            break;
        case 3:
            rentalsMenu();
            break;
        case 4:
            invoicesMenu();
            break;
        case 5:
            timeMenu();
            break;
        case 0:
            running_ = false;
            break;
        default:
            throw DomainError("MSG-039");
    }
}

void App::handleClientOption(int option) {
    switch (option) {
        case 1: {
            out_ << "Nombre: ";
            const std::string name = readLine();
            out_ << "Canal (1 WhatsApp, 2 Facebook, 3 Instagram): ";
            const int channel = readInt();
            out_ << "Dato de contacto: ";
            const std::string address = readLine();
            Client& client = system_->clientService().create(
                name, Contact(channelFromOption(channel), address));
            out_ << "MSG-002: " << messageText("MSG-002") << '\n';
            printClient(client);
            break;
        }
        case 2: {
            const auto clients = system_->clientService().list();
            if (clients.empty()) {
                out_ << "MSG-042: " << messageText("MSG-042") << '\n';
            } else {
                for (const Client* client : clients) {
                    printClient(*client);
                }
            }
            break;
        }
        case 3: {
            out_ << "ID: ";
            const int id = readInt();
            out_ << "Nombre: ";
            const std::string name = readLine();
            out_ << "Canal (1 WhatsApp, 2 Facebook, 3 Instagram): ";
            const int channel = readInt();
            out_ << "Dato de contacto: ";
            const std::string address = readLine();
            system_->clientService().update(
                id, name, Contact(channelFromOption(channel), address));
            out_ << "MSG-003: " << messageText("MSG-003") << '\n';
            break;
        }
        case 4: {
            out_ << "ID: ";
            const int id = readInt();
            system_->clientService().remove(id);
            out_ << "MSG-004: " << messageText("MSG-004") << '\n';
            break;
        }
        default:
            throw DomainError("MSG-039");
    }
}

void App::handleRestroomOption(int option) {
    switch (option) {
        case 1: {
            out_ << "Código: ";
            const std::string code = readLine();
            out_ << "Tarifa diaria (ARS): ";
            const Money rate = Money::parse(readLine());
            PortableRestroom& restroom =
                system_->restroomService().create(code, rate);
            out_ << "MSG-005: " << messageText("MSG-005") << '\n';
            printRestroom(restroom);
            break;
        }
        case 2: {
            const auto restrooms = system_->restroomService().list();
            if (restrooms.empty()) {
                out_ << "MSG-043: " << messageText("MSG-043") << '\n';
            } else {
                for (const PortableRestroom* restroom : restrooms) {
                    printRestroom(*restroom);
                }
            }
            break;
        }
        case 3: {
            out_ << "ID: ";
            const int id = readInt();
            out_ << "Código: ";
            const std::string code = readLine();
            out_ << "Tarifa diaria (ARS): ";
            const Money rate = Money::parse(readLine());
            system_->restroomService().update(id, code, rate);
            out_ << "MSG-006: " << messageText("MSG-006") << '\n';
            break;
        }
        case 4: {
            out_ << "ID: ";
            const int id = readInt();
            system_->restroomService().remove(id);
            out_ << "MSG-007: " << messageText("MSG-007") << '\n';
            break;
        }
        default:
            throw DomainError("MSG-039");
    }
}

void App::handleRentalOption(int option) {
    switch (option) {
        case 1: {
            out_ << "ID cliente: ";
            const int clientId = readInt();
            out_ << "IDs de cubículos (separados por coma): ";
            const std::vector<int> restroomIds = readIdList();
            out_ << "Desde (YYYY-MM-DD): ";
            const Date desde = Date::parse(readLine());
            out_ << "Hasta (YYYY-MM-DD): ";
            const Date hasta = Date::parse(readLine());
            out_ << "Dirección de entrega: ";
            const std::string address = readLine();
            Rental& rental = system_->rentalService().create(
                clientId, restroomIds, desde, hasta, address);
            out_ << "MSG-010: " << messageText("MSG-010") << '\n';
            Invoice* invoice = system_->invoices().findByRental(rental.id());
            if (invoice != nullptr) {
                out_ << "Factura " << invoice->number()
                     << " | Total: ARS " << invoice->total().toString()
                     << " | Estado: " << invoiceStatusName(invoice->status())
                     << '\n';
            }
            break;
        }
        case 2: {
            const auto rentals = system_->rentalService().list();
            if (rentals.empty()) {
                out_ << "MSG-044: " << messageText("MSG-044") << '\n';
            } else {
                for (const Rental* rental : rentals) {
                    printRental(*rental);
                }
            }
            break;
        }
        case 3: {
            out_ << "ID: ";
            const int id = readInt();
            out_ << "Dirección: ";
            const std::string address = readLine();
            system_->rentalService().changeAddress(id, address);
            out_ << "MSG-012: " << messageText("MSG-012") << '\n';
            break;
        }
        case 4: {
            out_ << "ID: ";
            const int id = readInt();
            const bool refunded = system_->rentalService().cancel(id);
            out_ << "MSG-011: " << messageText("MSG-011") << '\n';
            Invoice* invoice = system_->invoices().findByRental(id);
            if (invoice != nullptr) {
                out_ << "Factura " << invoice->number() << " | "
                     << invoiceStatusName(invoice->status())
                     << (refunded ? " (reintegro total)"
                                  : " (sin reintegro)")
                     << '\n';
            }
            break;
        }
        default:
            throw DomainError("MSG-039");
    }
}

void App::handleInvoiceOption(int option) {
    switch (option) {
        case 1: {
            const auto invoices = system_->invoiceService().list();
            if (invoices.empty()) {
                out_ << "MSG-045: " << messageText("MSG-045") << '\n';
            } else {
                for (const Invoice* invoice : invoices) {
                    printInvoiceSummary(*invoice);
                }
            }
            break;
        }
        case 2: {
            out_ << "Número de factura: ";
            const std::string number = trim(readLine());
            Invoice* invoice = system_->invoices().findByNumber(number);
            if (invoice == nullptr) {
                throw DomainError("MSG-041");
            }
            printInvoiceDetail(*invoice);
            break;
        }
        default:
            throw DomainError("MSG-039");
    }
}

std::string App::readLine() {
    std::string line;
    if (!std::getline(in_, line)) {
        running_ = false;
        eof_ = true;
        return {};
    }
    return line;
}

int App::readInt() {
    const std::string line = trim(readLine());
    if (eof_) {
        return 0;
    }
    try {
        size_t position = 0;
        const int value = std::stoi(line, &position);
        if (position != line.size()) {
            throw std::invalid_argument("trailing");
        }
        return value;
    } catch (...) {
        throw DomainError("MSG-040");
    }
}

std::vector<int> App::readIdList() {
    const std::string line = readLine();
    std::vector<int> ids;
    for (const std::string& part : split(line, ',')) {
        const std::string value = trim(part);
        if (value.empty()) {
            continue;
        }
        try {
            size_t position = 0;
            const int id = std::stoi(value, &position);
            if (position != value.size()) {
                throw std::invalid_argument("trailing");
            }
            ids.push_back(id);
        } catch (...) {
            throw DomainError("MSG-040");
        }
    }
    if (ids.empty()) {
        throw DomainError("MSG-027");
    }
    return ids;
}

void App::printError(const std::string& code) {
    out_ << code << ": " << messageText(code) << '\n';
}

void App::printClient(const Client& client) {
    out_ << '[' << client.id() << "] " << client.name() << " | "
         << channelName(client.contact().channel()) << ": "
         << client.contact().address() << '\n';
}

void App::printRestroom(const PortableRestroom& restroom) {
    out_ << '[' << restroom.id() << "] " << restroom.code() << " | ARS "
         << restroom.dailyRate().toString() << "/día | "
         << restroomStateName(restroom.state()) << '\n';
}

void App::printRental(const Rental& rental) {
    out_ << '[' << rental.id() << "] Cliente: " << rental.client().name()
         << " | Cubículos: ";
    bool first = true;
    for (const PortableRestroom* restroom : rental.restrooms()) {
        if (!first) {
            out_ << ", ";
        }
        first = false;
        out_ << restroom->code();
    }
    out_ << "\n    Período: " << rental.desde().toString() << " -> "
         << rental.hasta().toString() << " (" << rental.days() << " días)"
         << " | Dirección: " << rental.address() << '\n';
    out_ << "    Estado: " << rentalStatusName(rental.status());
    const Invoice* invoice = system_->invoices().findByRental(rental.id());
    if (invoice != nullptr) {
        out_ << " | Factura: " << invoice->number() << " | "
             << invoiceStatusName(invoice->status()) << " | ARS "
             << invoice->total().toString();
    }
    out_ << '\n';
}

void App::printInvoiceSummary(const Invoice& invoice) {
    out_ << '[' << invoice.number() << "] Alquiler: " << invoice.rentalId();
    const Rental* rental = system_->rentals().find(invoice.rentalId());
    if (rental != nullptr) {
        out_ << " | Cliente: " << rental->client().name();
    }
    out_ << " | Emitida: " << invoice.issuedOn().toString() << " | ARS "
         << invoice.total().toString() << " | "
         << invoiceStatusName(invoice.status()) << '\n';
}

void App::printInvoiceDetail(const Invoice& invoice) {
    out_ << "Factura " << invoice.number() << '\n';
    out_ << "Alquiler: " << invoice.rentalId();
    const Rental* rental = system_->rentals().find(invoice.rentalId());
    if (rental != nullptr) {
        out_ << " | Cliente: " << rental->client().name();
    }
    out_ << '\n';
    out_ << "Emitida: " << invoice.issuedOn().toString() << '\n';
    if (rental != nullptr) {
        out_ << "Período: " << rental->desde().toString() << " -> "
             << rental->hasta().toString() << " (" << rental->days()
             << " días)\n";
        out_ << "Cubículos: ";
        bool first = true;
        for (const PortableRestroom* restroom : rental->restrooms()) {
            if (!first) {
                out_ << ", ";
            }
            first = false;
            out_ << restroom->code() << " (ARS "
                 << restroom->dailyRate().toString() << "/día)";
        }
        out_ << '\n';
    }
    out_ << "Total: ARS " << invoice.total().toString() << '\n';
    out_ << "Estado: " << invoiceStatusName(invoice.status()) << '\n';
}

}  // namespace qbgotec
