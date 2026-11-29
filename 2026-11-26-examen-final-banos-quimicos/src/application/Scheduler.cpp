#include "application/Scheduler.hpp"

namespace qbgotec {

Scheduler::Scheduler(SimulatedClock& clock, RentalService& service)
    : clock_(clock), service_(service) {}

std::vector<Date> Scheduler::advanceTo(const Date& target) {
    std::vector<Date> applied;
    while (clock_.today() < target) {
        clock_.advance(1);
        service_.tick();
        applied.push_back(clock_.today());
    }
    return applied;
}

}  // namespace qbgotec
