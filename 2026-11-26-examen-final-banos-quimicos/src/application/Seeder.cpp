#include "application/Seeder.hpp"

#include <stdexcept>
#include <string>
#include <vector>

#include "application/ClientService.hpp"
#include "application/RentalService.hpp"
#include "application/RestroomService.hpp"
#include "domain/Contact.hpp"
#include "domain/Date.hpp"
#include "domain/DomainError.hpp"
#include "domain/Money.hpp"

namespace qbgotec {

DemoFixture makeDemoFixture() {
    DemoFixture fixture;
    fixture.clients = {
        {"Hotel Costa", 1, "+5491155550001"},
        {"Municipalidad de San Isidro", 2, "municipalidad.sanisidro"},
        {"Constructora del Norte", 3, "constructora.norte"},
    };
    fixture.restrooms = {
        {"CUB-001", "15000.00"},
        {"CUB-002", "20000.00"},
        {"CUB-003", "18000.00"},
    };
    fixture.rental = {0, {0, 1}, 2, 4,
                      "Av. Costanera 1200, Vicente López"};
    return fixture;
}

Seeder::Seeder(ClientService& clients, RestroomService& restrooms,
               RentalService& rentals, const Clock& clock)
    : clients_(clients),
      restrooms_(restrooms),
      rentals_(rentals),
      clock_(clock) {}

void Seeder::apply(const DemoFixture& fixture) {
    if (fixture.clients.empty() || fixture.restrooms.empty() ||
        fixture.rental.restroomIndexes.empty()) {
        throw DomainError("MSG-050");
    }
    if (fixture.rental.clientIndex < 0 ||
        static_cast<size_t>(fixture.rental.clientIndex) >= fixture.clients.size()) {
        throw DomainError("MSG-050");
    }
    for (int index : fixture.rental.restroomIndexes) {
        if (index < 0 || static_cast<size_t>(index) >= fixture.restrooms.size()) {
            throw DomainError("MSG-050");
        }
    }

    std::vector<int> clientIds;
    for (const ClientSpec& spec : fixture.clients) {
        clientIds.push_back(clients_
                                .create(spec.name,
                                        Contact(channelFromOption(spec.channel),
                                                spec.address))
                                .id());
    }

    std::vector<int> restroomIds;
    for (const RestroomSpec& spec : fixture.restrooms) {
        restroomIds.push_back(
            restrooms_.create(spec.code, Money::parse(spec.dailyRate)).id());
    }

    std::vector<int> rented;
    for (int index : fixture.rental.restroomIndexes) {
        rented.push_back(restroomIds[static_cast<size_t>(index)]);
    }

    const Date today = clock_.today();
    rentals_.create(clientIds[static_cast<size_t>(fixture.rental.clientIndex)],
                    rented, today.addDays(fixture.rental.desdeOffset),
                    today.addDays(fixture.rental.hastaOffset),
                    fixture.rental.address);
}

}  // namespace qbgotec
