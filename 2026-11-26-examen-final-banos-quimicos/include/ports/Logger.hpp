#pragma once

#include <string>

namespace qbgotec {

class Logger {
public:
    virtual ~Logger() = default;
    virtual void log(const std::string& event) = 0;
};

}  // namespace qbgotec
