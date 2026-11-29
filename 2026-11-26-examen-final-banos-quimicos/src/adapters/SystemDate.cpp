#include "adapters/SystemDate.hpp"

#include <ctime>

namespace qbgotec {

Date systemToday() {
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_r(&now, &local);
    return Date(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
}

}  // namespace qbgotec
