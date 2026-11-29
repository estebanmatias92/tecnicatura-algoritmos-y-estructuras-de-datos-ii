#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

#include "adapters/FileDate.hpp"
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

TEST(FileDateTest, CreatesFileWithSystemDateWhenMissing) {
    const std::filesystem::path root = tempRoot("qbgotec_file_date_missing");
    const std::filesystem::path path = root / "nested" / "fecha.txt";
    FileDate file(path.string());

    EXPECT_EQ(file.today(), systemToday());
    ASSERT_TRUE(std::filesystem::exists(path));
    EXPECT_EQ(readAll(path), systemToday().toString() + "\n");

    std::filesystem::remove_all(root);
}

TEST(FileDateTest, WritesAndReadsDate) {
    const std::filesystem::path root = tempRoot("qbgotec_file_date_roundtrip");
    const std::filesystem::path path = root / "fecha.txt";
    FileDate file(path.string());

    file.setToday(Date(2026, 12, 1));

    EXPECT_EQ(file.today(), Date(2026, 12, 1));
    EXPECT_EQ(readAll(path), "2026-12-01\n");

    std::filesystem::remove_all(root);
}

TEST(FileDateTest, RejectsInvalidContent) {
    const std::filesystem::path root = tempRoot("qbgotec_file_date_invalid");
    const std::filesystem::path path = root / "fecha.txt";
    std::filesystem::create_directories(root);
    std::ofstream(path) << "2026-13-01\n";
    FileDate file(path.string());

    expectCode([&file] { file.today(); }, "MSG-049");

    std::filesystem::remove_all(root);
}

TEST(FileDateTest, InitializesEmptyFile) {
    const std::filesystem::path root = tempRoot("qbgotec_file_date_empty");
    const std::filesystem::path path = root / "fecha.txt";
    std::filesystem::create_directories(root);
    std::ofstream(path) << "\n";
    FileDate file(path.string());

    EXPECT_EQ(file.today(), systemToday());

    std::filesystem::remove_all(root);
}

}  // namespace qbgotec::test
