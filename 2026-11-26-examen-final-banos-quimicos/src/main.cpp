#include <iostream>

#include "adapters/App.hpp"

int main() {
    qbgotec::App app(std::cin, std::cout);
    return app.run();
}
