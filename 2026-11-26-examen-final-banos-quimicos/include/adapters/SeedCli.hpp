#pragma once

#include <ostream>
#include <string>
#include <vector>

#include "ports/SeedStore.hpp"

namespace qbgotec {

class SeedCli {
public:
    SeedCli(SeedStore& store, std::ostream& out);

    int run(const std::vector<std::string>& args);

private:
    void show();
    void usage();

    SeedStore& store_;
    std::ostream& out_;
};

}  // namespace qbgotec
