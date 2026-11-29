#pragma once

#include <vector>

#include "domain/Date.hpp"
#include "application/RentalService.hpp"
#include "adapters/SimulatedClock.hpp"

namespace qbgotec {

class Scheduler {
public:
    Scheduler(SimulatedClock& clock, RentalService& service);

    std::vector<Date> advanceTo(const Date& target);

private:
    SimulatedClock& clock_;
    RentalService& service_;
};

}  // namespace qbgotec
