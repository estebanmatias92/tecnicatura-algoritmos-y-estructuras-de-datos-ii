#pragma once

#include <string>

#include "ports/SeedStore.hpp"

namespace qbgotec {

class FileSeedStore : public SeedStore {
public:
    explicit FileSeedStore(std::string path);

    bool hasPending() const override;
    DemoFixture load() const override;
    void save(const DemoFixture& fixture) const override;
    void consume() override;

    const std::string& path() const { return path_; }

private:
    std::string path_;
};

}  // namespace qbgotec
