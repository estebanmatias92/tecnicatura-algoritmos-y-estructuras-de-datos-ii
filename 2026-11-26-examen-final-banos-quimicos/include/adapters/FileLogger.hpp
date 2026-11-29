#pragma once

#include <fstream>
#include <string>

#include "ports/Clock.hpp"
#include "ports/Logger.hpp"

namespace qbgotec {

class FileLogger : public Logger {
public:
    FileLogger(std::string path, const Clock& clock);

    void log(const std::string& event) override;

private:
    std::ofstream out_;
    const Clock& clock_;
};

}  // namespace qbgotec
