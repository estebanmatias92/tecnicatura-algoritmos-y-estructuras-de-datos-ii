#include "adapters/FileLogger.hpp"

#include <filesystem>
#include <stdexcept>
#include <utility>

namespace qbgotec {

FileLogger::FileLogger(std::string path, const Clock& clock)
    : clock_(clock) {
    const std::filesystem::path filePath(path);
    if (filePath.has_parent_path()) {
        std::filesystem::create_directories(filePath.parent_path());
    }
    out_.open(path, std::ios::app);
    if (!out_) {
        throw std::runtime_error("No se pudo abrir " + path);
    }
}

void FileLogger::log(const std::string& event) {
    out_ << '[' << clock_.today().toString() << "] " << event << '\n';
    out_.flush();
}

}  // namespace qbgotec
