#include <gtest/gtest.h>

#include <ctime>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>

#include "adapters/FileLogger.hpp"
#include "adapters/ChannelMessageFactory.hpp"
#include "adapters/SimulatedClock.hpp"
#include "adapters/SystemDate.hpp"
#include "support/test_support.hpp"

namespace qbgotec::test {
namespace {

std::string readAll(const std::filesystem::path& path) {
    std::ifstream in(path);
    return std::string(std::istreambuf_iterator<char>(in),
                       std::istreambuf_iterator<char>());
}

std::filesystem::path tempRoot(const std::string& name) {
    const std::filesystem::path root =
        std::filesystem::temp_directory_path() / name;
    std::filesystem::remove_all(root);
    return root;
}

}  // namespace

TEST(FileLoggerTest, AppendsDatedLinesAndCreatesDirectories) {
    const std::filesystem::path root = tempRoot("qbgotec_file_logger_test");
    const std::filesystem::path path = root / "nested" / "acciones.log";
    SimulatedClock clock(Date(2026, 11, 28));

    {
        FileLogger logger(path.string(), clock);
        logger.log("MSG-001 alta");
    }
    {
        FileLogger logger(path.string(), clock);
        logger.log("MSG-002 baja");
    }

    ASSERT_TRUE(std::filesystem::exists(path));
    const std::string content = readAll(path);
    EXPECT_NE(content.find("[2026-11-28] MSG-001 alta"), std::string::npos);
    EXPECT_NE(content.find("[2026-11-28] MSG-002 baja"), std::string::npos);
    std::filesystem::remove_all(root);
}

TEST(FileLoggerTest, ThrowsWhenPathIsADirectory) {
    const std::filesystem::path root = tempRoot("qbgotec_file_logger_dir");
    std::filesystem::create_directories(root);
    SimulatedClock clock(Date(2026, 11, 28));

    EXPECT_THROW(
        {
            FileLogger logger(root.string(), clock);
            (void)logger;
        },
        std::runtime_error);

    std::filesystem::remove_all(root);
}

TEST(SystemDateTest, ReturnsLocalCalendarDate) {
    const Date today = systemToday();
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_r(&now, &local);

    EXPECT_EQ(today, Date(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday));
    EXPECT_GE(today.serial(), Date(2020, 1, 1).serial());
}

TEST(MessageFactoryTest, SelectsTheChannelMessage) {
    SpyMessage whatsapp;
    SpyMessage facebook;
    SpyMessage instagram;
    ChannelMessageFactory factory(whatsapp, facebook, instagram);

    EXPECT_EQ(&factory.forContact(Contact(Channel::WhatsApp, "+5491155550001")),
              &whatsapp);
    EXPECT_EQ(&factory.forContact(Contact(Channel::Facebook, "acme")), &facebook);
    EXPECT_EQ(&factory.forContact(Contact(Channel::Instagram, "acme")), &instagram);
}

}  // namespace qbgotec::test
