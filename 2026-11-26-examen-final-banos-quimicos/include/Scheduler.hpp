#pragma once

#include "RentalService.hpp"
#include "SimulatedClock.hpp"

namespace qbgotec {

class Scheduler {
public:
    Scheduler(SimulatedClock& clock, RentalService& service);

    void setEnabled(bool enabled);
    bool enabled() const;
    int update(long long nowMillis);

private:
    SimulatedClock& clock_;
    RentalService& service_;
    bool enabled_{false};
    bool started_{false};
    long long lastMillis_{0};
    long long accumulatedMillis_{0};
};

}  // namespace qbgotec
