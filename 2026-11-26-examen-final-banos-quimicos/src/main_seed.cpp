#include <iostream>
#include <string>
#include <vector>

#include "adapters/FileSeedStore.hpp"
#include "adapters/SeedCli.hpp"

int main(int argc, char** argv) {
    qbgotec::FileSeedStore store("runtime/seed.fixture");
    qbgotec::SeedCli cli(store, std::cout);

    std::vector<std::string> args;
    for (int index = 1; index < argc; ++index) {
        args.emplace_back(argv[index]);
    }
    return cli.run(args);
}
