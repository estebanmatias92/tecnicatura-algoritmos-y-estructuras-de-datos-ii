#pragma once

#include "ports/SeedStore.hpp"

namespace qbgotec {

class ClientService;
class Clock;
class RentalService;
class RestroomService;

class Seeder {
public:
    Seeder(ClientService& clients, RestroomService& restrooms,
           RentalService& rentals, const Clock& clock);

    void apply(const DemoFixture& fixture);

private:
    ClientService& clients_;
    RestroomService& restrooms_;
    RentalService& rentals_;
    const Clock& clock_;
};

DemoFixture makeDemoFixture();

}  // namespace qbgotec
