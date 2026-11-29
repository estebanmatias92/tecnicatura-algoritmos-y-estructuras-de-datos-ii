#include <gtest/gtest.h>

#include <filesystem>
#include <sstream>
#include <string>

#include "adapters/ClockCli.hpp"
#include "adapters/FileDate.hpp"

namespace qbgotec::test {
namespace {

std::filesystem::path tempRoot(const std::string& name) {
    const std::filesystem::path root =
        std::filesystem::temp_directory_path() / name;
    std::filesystem::remove_all(root);
    return root;
}

}  // namespace

TEST(ClockCliTest, ShowsCurrentDate) {
    const std::filesystem::path root = tempRoot("qbgotec_clock_cli_show");
    FileDate file((root / "fecha.txt").string());
    file.setToday(Date(2026, 11, 28));
    std::ostringstream out;
    ClockCli cli(file, out);

    EXPECT_EQ(cli.run({"show"}), 0);
    EXPECT_NE(out.str().find("2026-11-28"), std::string::npos);

    std::filesystem::remove_all(root);
}

TEST(ClockCliTest, DefaultsToShow) {
    const std::filesystem::path root = tempRoot("qbgotec_clock_cli_default");
    FileDate file((root / "fecha.txt").string());
    file.setToday(Date(2026, 11, 28));
    std::ostringstream out;
    ClockCli cli(file, out);

    EXPECT_EQ(cli.run({}), 0);
    EXPECT_NE(out.str().find("2026-11-28"), std::string::npos);

    std::filesystem::remove_all(root);
}

TEST(ClockCliTest, AdvancesDays) {
    const std::filesystem::path root = tempRoot("qbgotec_clock_cli_advance");
    FileDate file((root / "fecha.txt").string());
    file.setToday(Date(2026, 11, 28));
    std::ostringstream out;
    ClockCli cli(file, out);

    EXPECT_EQ(cli.run({"advance", "3"}), 0);
    EXPECT_EQ(file.today(), Date(2026, 12, 1));
    EXPECT_NE(out.str().find("2026-12-01"), std::string::npos);

    std::filesystem::remove_all(root);
}

TEST(ClockCliTest, AdvanceDefaultsToOneDay) {
    const std::filesystem::path root = tempRoot("qbgotec_clock_cli_one_day");
    FileDate file((root / "fecha.txt").string());
    file.setToday(Date(2026, 11, 28));
    std::ostringstream out;
    ClockCli cli(file, out);

    EXPECT_EQ(cli.run({"advance"}), 0);
    EXPECT_EQ(file.today(), Date(2026, 11, 29));

    std::filesystem::remove_all(root);
}

TEST(ClockCliTest, RejectsInvalidAdvance) {
    const std::filesystem::path root = tempRoot("qbgotec_clock_cli_invalid");
    FileDate file((root / "fecha.txt").string());
    file.setToday(Date(2026, 11, 28));
    std::ostringstream out;
    ClockCli cli(file, out);

    EXPECT_EQ(cli.run({"advance", "0"}), 1);
    EXPECT_EQ(cli.run({"advance", "abc"}), 1);
    EXPECT_EQ(cli.run({"advance", "2", "extra"}), 1);
    EXPECT_EQ(file.today(), Date(2026, 11, 28));

    std::filesystem::remove_all(root);
}

TEST(ClockCliTest, SetsForwardDate) {
    const std::filesystem::path root = tempRoot("qbgotec_clock_cli_set");
    FileDate file((root / "fecha.txt").string());
    file.setToday(Date(2026, 11, 28));
    std::ostringstream out;
    ClockCli cli(file, out);

    EXPECT_EQ(cli.run({"set", "2026-12-01"}), 0);
    EXPECT_EQ(file.today(), Date(2026, 12, 1));

    std::filesystem::remove_all(root);
}

TEST(ClockCliTest, RejectsBackwardDate) {
    const std::filesystem::path root = tempRoot("qbgotec_clock_cli_backward");
    FileDate file((root / "fecha.txt").string());
    file.setToday(Date(2026, 12, 1));
    std::ostringstream out;
    ClockCli cli(file, out);

    EXPECT_EQ(cli.run({"set", "2026-11-30"}), 1);
    EXPECT_EQ(file.today(), Date(2026, 12, 1));
    EXPECT_NE(out.str().find("retroceder"), std::string::npos);

    std::filesystem::remove_all(root);
}

TEST(ClockCliTest, RejectsInvalidDate) {
    const std::filesystem::path root = tempRoot("qbgotec_clock_cli_bad_date");
    FileDate file((root / "fecha.txt").string());
    file.setToday(Date(2026, 11, 28));
    std::ostringstream out;
    ClockCli cli(file, out);

    EXPECT_EQ(cli.run({"set", "2026-13-01"}), 1);
    EXPECT_NE(out.str().find("MSG-049"), std::string::npos);

    std::filesystem::remove_all(root);
}

TEST(ClockCliTest, UnknownCommandShowsUsage) {
    const std::filesystem::path root = tempRoot("qbgotec_clock_cli_usage");
    FileDate file((root / "fecha.txt").string());
    std::ostringstream out;
    ClockCli cli(file, out);

    EXPECT_EQ(cli.run({"nope"}), 1);
    EXPECT_NE(out.str().find("Uso:"), std::string::npos);

    std::filesystem::remove_all(root);
}

}  // namespace qbgotec::test
