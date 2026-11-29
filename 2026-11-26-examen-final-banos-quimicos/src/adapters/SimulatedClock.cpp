#include "adapters/SimulatedClock.hpp"

namespace qbgotec {

SimulatedClock::SimulatedClock(Date today) : today_(today) {}

Date SimulatedClock::today() const {
    return today_;
}

void SimulatedClock::advance(int days) {
    today_ = today_.addDays(days);
}

}  // namespace qbgotec
