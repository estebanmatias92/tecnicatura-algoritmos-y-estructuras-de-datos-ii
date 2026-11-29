#include "adapters/ClockCli.hpp"

#include <exception>
#include <string>

#include "domain/DomainError.hpp"
#include "shared/MessageCatalog.hpp"

namespace qbgotec {
namespace {

bool parseDays(const std::string& text, int& days) {
    try {
        size_t position = 0;
        const long value = std::stol(text, &position);
        if (position != text.size() || value <= 0 || value > 36500) {
            return false;
        }
        days = static_cast<int>(value);
        return true;
    } catch (...) {
        return false;
    }
}

}  // namespace

ClockCli::ClockCli(FileDate& file, std::ostream& out) : file_(file), out_(out) {}

int ClockCli::run(const std::vector<std::string>& args) {
    try {
        if (args.empty() || args[0] == "show") {
            if (args.size() > 1) {
                usage();
                return 1;
            }
            show();
            return 0;
        }

        if (args[0] == "advance") {
            int days = 1;
            if (args.size() > 2 ||
                (args.size() == 2 && !parseDays(args[1], days))) {
                out_ << "Error: días inválidos.\n";
                return 1;
            }
            const Date target = file_.today().addDays(days);
            file_.setToday(target);
            out_ << "Fecha simulada: " << target.toString() << '\n';
            return 0;
        }

        if (args[0] == "set") {
            if (args.size() != 2) {
                usage();
                return 1;
            }
            const Date target = Date::parse(args[1]);
            const Date current = file_.today();
            if (target < current) {
                out_ << "Error: no se puede retroceder la fecha (actual: "
                     << current.toString() << ").\n";
                return 1;
            }
            file_.setToday(target);
            out_ << "Fecha simulada: " << target.toString() << '\n';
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

void ClockCli::show() {
    out_ << "Fecha simulada: " << file_.today().toString() << '\n';
}

void ClockCli::usage() {
    out_ << "Uso: qbgotec-clock <show|advance [días]|set YYYY-MM-DD>\n";
}

}  // namespace qbgotec
