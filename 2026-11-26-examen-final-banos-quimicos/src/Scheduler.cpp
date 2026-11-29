#include "Scheduler.hpp"

namespace qbgotec {

Scheduler::Scheduler(SimulatedClock& clock, RentalService& service)
    : clock_(clock), service_(service) {}

void Scheduler::setEnabled(bool enabled) {
    enabled_ = enabled;
    started_ = false;
    lastMillis_ = 0;
    accumulatedMillis_ = 0;
}

bool Scheduler::enabled() const {
    return enabled_;
}

int Scheduler::update(long long nowMillis) {
    if (!enabled_) {
        started_ = false;
        accumulatedMillis_ = 0;
        return 0;
    }

    if (!started_) {
        started_ = true;
        lastMillis_ = nowMillis;
        return 0;
    }

    long long delta = nowMillis - lastMillis_;
    lastMillis_ = nowMillis;
    if (delta < 0) {
        delta = 0;
    }
    accumulatedMillis_ += delta;

    const int days = static_cast<int>(accumulatedMillis_ / 1000);
    accumulatedMillis_ %= 1000;

    for (int day = 0; day < days; ++day) {
        clock_.advance(1);
        service_.tick();
    }
    return days;
}

}  // namespace qbgotec
