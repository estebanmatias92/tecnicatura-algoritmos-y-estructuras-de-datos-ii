#pragma once

#include <string>
#include <vector>

namespace qbgotec {

struct ClientSpec {
    std::string name;
    int channel{1};
    std::string address;
};

struct RestroomSpec {
    std::string code;
    std::string dailyRate;
};

struct RentalSpec {
    int clientIndex{0};
    std::vector<int> restroomIndexes;
    int desdeOffset{0};
    int hastaOffset{0};
    std::string address;
};

struct DemoFixture {
    std::vector<ClientSpec> clients;
    std::vector<RestroomSpec> restrooms;
    RentalSpec rental;
};

class SeedStore {
public:
    virtual ~SeedStore() = default;
    virtual bool hasPending() const = 0;
    virtual DemoFixture load() const = 0;
    virtual void save(const DemoFixture& fixture) const = 0;
    virtual void consume() = 0;
};

}  // namespace qbgotec
