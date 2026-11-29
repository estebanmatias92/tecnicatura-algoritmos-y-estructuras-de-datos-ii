#pragma once

#include "ports/Clock.hpp"

namespace qbgotec {

class SimulatedClock : public Clock {
public:
    explicit SimulatedClock(Date today);

    Date today() const override;
    void advance(int days = 1);

private:
    Date today_;
};

}  // namespace qbgotec
