#include "domain/DomainError.hpp"

#include <utility>

namespace qbgotec {

DomainError::DomainError(std::string code)
    : std::runtime_error(code), code_(std::move(code)) {}

}  // namespace qbgotec
