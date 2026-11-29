#include "adapters/FileSeedStore.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "domain/DomainError.hpp"
#include "shared/Text.hpp"

namespace qbgotec {
namespace {

int parseNumber(const std::string& text) {
    try {
        size_t position = 0;
        const long value = std::stol(text, &position);
        if (position != text.size() || value < -100000 || value > 100000) {
            throw DomainError("MSG-050");
        }
        return static_cast<int>(value);
    } catch (const DomainError&) {
        throw;
    } catch (...) {
        throw DomainError("MSG-050");
    }
}

std::vector<int> parseNumberList(const std::string& text) {
    std::vector<int> values;
    for (const std::string& part : split(text, ',')) {
        const std::string value = trim(part);
        if (value.empty()) {
            continue;
        }
        values.push_back(parseNumber(value));
    }
    return values;
}

std::vector<std::string> readLines(const std::string& path) {
    std::ifstream in(path);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        const std::string text = trim(line);
        if (!text.empty() && text.front() != '#') {
            lines.push_back(text);
        }
    }
    return lines;
}

}  // namespace

FileSeedStore::FileSeedStore(std::string path) : path_(std::move(path)) {}

bool FileSeedStore::hasPending() const {
    return std::filesystem::exists(path_);
}

DemoFixture FileSeedStore::load() const {
    const std::vector<std::string> lines = readLines(path_);
    DemoFixture fixture;
    bool hasRental = false;

    for (const std::string& line : lines) {
        const std::vector<std::string> fields = split(line, '|');
        if (fields.empty()) {
            throw DomainError("MSG-050");
        }
        const std::string kind = trim(fields[0]);

        if (kind == "CLIENTE") {
            if (fields.size() != 4) {
                throw DomainError("MSG-050");
            }
            fixture.clients.push_back(
                {trim(fields[1]), parseNumber(trim(fields[2])), trim(fields[3])});
        } else if (kind == "CUBICULO") {
            if (fields.size() != 3) {
                throw DomainError("MSG-050");
            }
            fixture.restrooms.push_back({trim(fields[1]), trim(fields[2])});
        } else if (kind == "ALQUILER") {
            if (hasRental || fields.size() != 6) {
                throw DomainError("MSG-050");
            }
            hasRental = true;
            fixture.rental.clientIndex = parseNumber(trim(fields[1]));
            fixture.rental.restroomIndexes = parseNumberList(fields[2]);
            fixture.rental.desdeOffset = parseNumber(trim(fields[3]));
            fixture.rental.hastaOffset = parseNumber(trim(fields[4]));
            fixture.rental.address = trim(fields[5]);
        } else {
            throw DomainError("MSG-050");
        }
    }

    if (!hasRental || fixture.clients.empty() || fixture.restrooms.empty()) {
        throw DomainError("MSG-050");
    }
    return fixture;
}

void FileSeedStore::save(const DemoFixture& fixture) const {
    const std::filesystem::path filePath(path_);
    if (filePath.has_parent_path()) {
        std::filesystem::create_directories(filePath.parent_path());
    }

    std::ostringstream out;
    for (const ClientSpec& client : fixture.clients) {
        out << "CLIENTE|" << client.name << '|' << client.channel << '|'
            << client.address << '\n';
    }
    for (const RestroomSpec& restroom : fixture.restrooms) {
        out << "CUBICULO|" << restroom.code << '|' << restroom.dailyRate << '\n';
    }
    out << "ALQUILER|" << fixture.rental.clientIndex << '|';
    bool first = true;
    for (int index : fixture.rental.restroomIndexes) {
        if (!first) {
            out << ',';
        }
        first = false;
        out << index;
    }
    out << '|' << (fixture.rental.desdeOffset >= 0 ? "+" : "") << fixture.rental.desdeOffset
        << '|' << (fixture.rental.hastaOffset >= 0 ? "+" : "") << fixture.rental.hastaOffset
        << '|' << fixture.rental.address << '\n';

    std::ofstream file(path_, std::ios::trunc);
    if (!file) {
        throw DomainError("MSG-050");
    }
    file << out.str();
}

void FileSeedStore::consume() {
    std::filesystem::remove(path_);
}

}  // namespace qbgotec
