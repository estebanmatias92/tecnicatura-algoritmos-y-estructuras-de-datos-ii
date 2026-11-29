#include <gtest/gtest.h>

#include <filesystem>
#include <sstream>
#include <string>

#include "adapters/FileSeedStore.hpp"
#include "adapters/SeedCli.hpp"
#include "application/Seeder.hpp"

namespace qbgotec::test {
namespace {

std::filesystem::path tempRoot(const std::string& name) {
    const std::filesystem::path root =
        std::filesystem::temp_directory_path() / name;
    std::filesystem::remove_all(root);
    return root;
}

}  // namespace

TEST(SeedCliTest, WritePreparesFixture) {
    const std::filesystem::path root = tempRoot("qbgotec_seed_cli_write");
    FileSeedStore store((root / "seed.fixture").string());
    std::ostringstream out;
    SeedCli cli(store, out);

    EXPECT_EQ(cli.run({"write"}), 0);
    EXPECT_TRUE(store.hasPending());
    EXPECT_NE(out.str().find("preparados"), std::string::npos);

    std::filesystem::remove_all(root);
}

TEST(SeedCliTest, DefaultsToWrite) {
    const std::filesystem::path root = tempRoot("qbgotec_seed_cli_default");
    FileSeedStore store((root / "seed.fixture").string());
    std::ostringstream out;
    SeedCli cli(store, out);

    EXPECT_EQ(cli.run({}), 0);
    EXPECT_TRUE(store.hasPending());

    std::filesystem::remove_all(root);
}

TEST(SeedCliTest, ShowsPendingFixture) {
    const std::filesystem::path root = tempRoot("qbgotec_seed_cli_show");
    FileSeedStore store((root / "seed.fixture").string());
    store.save(makeDemoFixture());
    std::ostringstream out;
    SeedCli cli(store, out);

    EXPECT_EQ(cli.run({"show"}), 0);
    EXPECT_NE(out.str().find("Clientes: 3"), std::string::npos);
    EXPECT_NE(out.str().find("Cubículos: 3"), std::string::npos);

    std::filesystem::remove_all(root);
}

TEST(SeedCliTest, ShowsEmptyState) {
    const std::filesystem::path root = tempRoot("qbgotec_seed_cli_empty");
    FileSeedStore store((root / "seed.fixture").string());
    std::ostringstream out;
    SeedCli cli(store, out);

    EXPECT_EQ(cli.run({"show"}), 0);
    EXPECT_NE(out.str().find("No hay datos"), std::string::npos);

    std::filesystem::remove_all(root);
}

TEST(SeedCliTest, ClearsFixture) {
    const std::filesystem::path root = tempRoot("qbgotec_seed_cli_clear");
    FileSeedStore store((root / "seed.fixture").string());
    store.save(makeDemoFixture());
    std::ostringstream out;
    SeedCli cli(store, out);

    EXPECT_EQ(cli.run({"clear"}), 0);
    EXPECT_FALSE(store.hasPending());

    std::filesystem::remove_all(root);
}

TEST(SeedCliTest, UnknownCommandShowsUsage) {
    const std::filesystem::path root = tempRoot("qbgotec_seed_cli_usage");
    FileSeedStore store((root / "seed.fixture").string());
    std::ostringstream out;
    SeedCli cli(store, out);

    EXPECT_EQ(cli.run({"nope"}), 1);
    EXPECT_NE(out.str().find("Uso:"), std::string::npos);

    std::filesystem::remove_all(root);
}

}  // namespace qbgotec::test
