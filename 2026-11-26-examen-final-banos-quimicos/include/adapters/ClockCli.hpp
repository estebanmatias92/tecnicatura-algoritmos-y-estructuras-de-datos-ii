#pragma once

#include <ostream>
#include <string>
#include <vector>

#include "adapters/FileDate.hpp"

namespace qbgotec {

class ClockCli {
public:
    ClockCli(FileDate& file, std::ostream& out);

    int run(const std::vector<std::string>& args);

private:
    void show();
    void usage();

    FileDate& file_;
    std::ostream& out_;
};

}  // namespace qbgotec
