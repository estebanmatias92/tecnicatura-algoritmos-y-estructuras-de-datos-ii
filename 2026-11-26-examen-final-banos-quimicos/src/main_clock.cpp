#include <iostream>
#include <string>
#include <vector>

#include "adapters/ClockCli.hpp"
#include "adapters/FileDate.hpp"

int main(int argc, char** argv) {
    qbgotec::FileDate file("runtime/fecha.txt");
    qbgotec::ClockCli cli(file, std::cout);

    std::vector<std::string> args;
    for (int index = 1; index < argc; ++index) {
        args.emplace_back(argv[index]);
    }
    return cli.run(args);
}
