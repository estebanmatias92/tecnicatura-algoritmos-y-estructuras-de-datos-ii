#include "adapters/FileDate.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <utility>

#include "adapters/SystemDate.hpp"
#include "shared/Text.hpp"

namespace qbgotec {

FileDate::FileDate(std::string path) : path_(std::move(path)) {}

Date FileDate::today() const {
    std::ifstream in(path_);
    if (!in) {
        const Date date = systemToday();
        setToday(date);
        return date;
    }

    std::string line;
    std::getline(in, line);
    const std::string text = trim(line);
    if (text.empty()) {
        const Date date = systemToday();
        setToday(date);
        return date;
    }
    return Date::parse(text);
}

void FileDate::setToday(const Date& date) const {
    const std::filesystem::path filePath(path_);
    if (filePath.has_parent_path()) {
        std::filesystem::create_directories(filePath.parent_path());
    }

    std::ofstream out(path_, std::ios::trunc);
    if (!out) {
        throw std::runtime_error("No se pudo escribir " + path_);
    }
    out << date.toString() << '\n';
}

}  // namespace qbgotec
