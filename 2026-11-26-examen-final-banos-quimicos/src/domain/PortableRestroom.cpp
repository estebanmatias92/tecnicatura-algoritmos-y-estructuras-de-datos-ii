#include "domain/PortableRestroom.hpp"

#include "domain/DomainError.hpp"
#include "shared/Text.hpp"

namespace qbgotec {

std::string restroomStateName(RestroomState state) {
    return state == RestroomState::DISPONIBLE ? "DISPONIBLE" : "RESERVADO";
}

PortableRestroom::PortableRestroom(int id, std::string code, Money dailyRate)
    : id_(id), code_(trim(code)), dailyRate_(dailyRate) {
    if (code_.empty()) {
        throw DomainError("MSG-022");
    }
    if (!dailyRate_.isPositive()) {
        throw DomainError("MSG-023");
    }
}

void PortableRestroom::reserve() {
    if (state_ != RestroomState::DISPONIBLE) {
        throw DomainError("MSG-029");
    }
    state_ = RestroomState::RESERVADO;
}

void PortableRestroom::release() {
    if (state_ == RestroomState::RESERVADO) {
        state_ = RestroomState::DISPONIBLE;
    }
}

void PortableRestroom::changeCode(const std::string& code) {
    std::string value = trim(code);
    if (value.empty()) {
        throw DomainError("MSG-022");
    }
    code_ = std::move(value);
}

void PortableRestroom::changeDailyRate(const Money& dailyRate) {
    if (!dailyRate.isPositive()) {
        throw DomainError("MSG-023");
    }
    dailyRate_ = dailyRate;
}

void PortableRestroom::markDeleted() {
    if (state_ == RestroomState::RESERVADO) {
        throw DomainError("MSG-036");
    }
    deleted_ = true;
}

}  // namespace qbgotec
