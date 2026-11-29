#pragma once

#include "domain/Date.hpp"

namespace qbgotec {

class DateSource {
public:
    virtual ~DateSource() = default;
    virtual Date today() const = 0;
};

}  // namespace qbgotec
