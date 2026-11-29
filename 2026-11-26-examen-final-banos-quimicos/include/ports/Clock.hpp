#pragma once

#include "domain/Date.hpp"

namespace qbgotec {

class Clock {
public:
    virtual ~Clock() = default;
    virtual Date today() const = 0;
};

}  // namespace qbgotec
