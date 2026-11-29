#pragma once

#include <memory>
#include <sstream>
#include <string>

#include "composition/System.hpp"
#include "support/test_support.hpp"

namespace qbgotec::test {

struct SystemFixture {
    std::ostringstream out;
    SimulatedClock clock{Date(2026, 11, 28)};
    SpyLogger* action{nullptr};
    SpyLogger* messages{nullptr};
    std::unique_ptr<System> system;

    SystemFixture() {
        auto actionLogger = std::make_unique<SpyLogger>();
        auto messageLogger = std::make_unique<SpyLogger>();
        action = actionLogger.get();
        messages = messageLogger.get();
        system = std::make_unique<System>(clock, std::move(actionLogger),
                                          std::move(messageLogger), out);
    }

    Client& addClient(const std::string& name = "Acme") {
        return system->clientService().create(
            name, Contact(Channel::WhatsApp, "+5491155550001"));
    }

    PortableRestroom& addRestroom(const std::string& code, long long cents) {
        return system->restroomService().create(code, Money::fromCents(cents));
    }
};

}  // namespace qbgotec::test
