#pragma once

#include <stdexcept>
#include <string>

namespace qbgotec {

class DomainError : public std::runtime_error {
public:
    explicit DomainError(std::string code);

    const std::string& code() const { return code_; }

private:
    std::string code_;
};

}  // namespace qbgotec
