#include "adapters/SeedCli.hpp"

#include <exception>

#include "application/Seeder.hpp"
#include "domain/DomainError.hpp"
#include "shared/MessageCatalog.hpp"

namespace qbgotec {

SeedCli::SeedCli(SeedStore& store, std::ostream& out) : store_(store), out_(out) {}

int SeedCli::run(const std::vector<std::string>& args) {
    try {
        if (args.empty() || args[0] == "write") {
            if (args.size() > 1) {
                usage();
                return 1;
            }
            store_.save(makeDemoFixture());
            out_ << "Datos de demostración preparados. Ejecutá 'make run' "
                    "para cargarlos.\n";
            return 0;
        }

        if (args[0] == "show") {
            if (args.size() > 1) {
                usage();
                return 1;
            }
            show();
            return 0;
        }

        if (args[0] == "clear") {
            if (args.size() > 1) {
                usage();
                return 1;
            }
            store_.consume();
            out_ << "Fixture de demostración descartada.\n";
            return 0;
        }

        usage();
        return 1;
    } catch (const DomainError& error) {
        out_ << error.code() << ": " << messageText(error.code()) << '\n';
        return 1;
    } catch (const std::exception& error) {
        out_ << "Error: " << error.what() << '\n';
        return 1;
    }
}

void SeedCli::show() {
    if (!store_.hasPending()) {
        out_ << "No hay datos de demostración pendientes.\n";
        return;
    }
    const DemoFixture fixture = store_.load();
    out_ << "Clientes: " << fixture.clients.size()
         << " | Cubículos: " << fixture.restrooms.size()
         << " | Alquiler: " << fixture.rental.desdeOffset << ".."
         << fixture.rental.hastaOffset << " (días relativos)\n";
}

void SeedCli::usage() {
    out_ << "Uso: qbgotec-seed <write|show|clear>\n";
}

}  // namespace qbgotec
