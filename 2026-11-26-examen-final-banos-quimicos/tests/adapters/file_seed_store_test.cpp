#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>

#include "adapters/FileSeedStore.hpp"
#include "application/Seeder.hpp"
#include "support/test_support.hpp"

namespace qbgotec::test {
namespace {

std::filesystem::path tempRoot(const std::string& name) {
    const std::filesystem::path root =
        std::filesystem::temp_directory_path() / name;
    std::filesystem::remove_all(root);
    return root;
}

}  // namespace

TEST(FileSeedStoreTest, SavesLoadsAndConsumes) {
    const std::filesystem::path root = tempRoot("qbgotec_seed_store_roundtrip");
    const std::filesystem::path path = root / "nested" / "seed.fixture";
    FileSeedStore store(path.string());
    const DemoFixture original = makeDemoFixture();

    EXPECT_FALSE(store.hasPending());
    store.save(original);
    EXPECT_TRUE(store.hasPending());

    const DemoFixture loaded = store.load();
    ASSERT_EQ(loaded.clients.size(), original.clients.size());
    EXPECT_EQ(loaded.clients[0].name, "Hotel Costa");
    EXPECT_EQ(loaded.clients[0].channel, 1);
    EXPECT_EQ(loaded.clients[2].address, "constructora.norte");
    ASSERT_EQ(loaded.restrooms.size(), original.restrooms.size());
    EXPECT_EQ(loaded.restrooms[0].code, "CUB-001");
    EXPECT_EQ(loaded.restrooms[0].dailyRate, "15000.00");
    EXPECT_EQ(loaded.rental.clientIndex, 0);
    EXPECT_EQ(loaded.rental.restroomIndexes, (std::vector<int>{0, 1}));
    EXPECT_EQ(loaded.rental.desdeOffset, 2);
    EXPECT_EQ(loaded.rental.hastaOffset, 4);
    EXPECT_EQ(loaded.rental.address, original.rental.address);

    store.consume();
    EXPECT_FALSE(store.hasPending());

    std::filesystem::remove_all(root);
}

TEST(FileSeedStoreTest, RejectsMalformedFixture) {
    const std::filesystem::path root = tempRoot("qbgotec_seed_store_bad");
    const std::filesystem::path path = root / "seed.fixture";
    std::filesystem::create_directories(root);
    std::ofstream(path) << "CLIENTE|Acme|1\n";
    FileSeedStore store(path.string());

    expectCode([&store] { store.load(); }, "MSG-050");

    std::filesystem::remove_all(root);
}

TEST(FileSeedStoreTest, RejectsFixtureWithoutRental) {
    const std::filesystem::path root = tempRoot("qbgotec_seed_store_no_rental");
    const std::filesystem::path path = root / "seed.fixture";
    std::filesystem::create_directories(root);
    std::ofstream(path) << "CLIENTE|Acme|1|+5491155550001\n"
                        << "CUBICULO|QR-001|15000.00\n";
    FileSeedStore store(path.string());

    expectCode([&store] { store.load(); }, "MSG-050");

    std::filesystem::remove_all(root);
}

}  // namespace qbgotec::test
