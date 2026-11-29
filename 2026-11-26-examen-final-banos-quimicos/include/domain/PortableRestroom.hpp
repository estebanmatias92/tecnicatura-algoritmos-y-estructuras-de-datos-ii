#pragma once

#include <string>

#include "domain/Money.hpp"

namespace qbgotec {

enum class RestroomState {
    DISPONIBLE,
    RESERVADO
};

std::string restroomStateName(RestroomState state);

class PortableRestroom {
public:
    PortableRestroom(int id, std::string code, Money dailyRate);

    int id() const { return id_; }
    const std::string& code() const { return code_; }
    const Money& dailyRate() const { return dailyRate_; }
    RestroomState state() const { return state_; }
    bool isDeleted() const { return deleted_; }

    void reserve();
    void release();
    void changeCode(const std::string& code);
    void changeDailyRate(const Money& dailyRate);
    void markDeleted();

private:
    int id_;
    std::string code_;
    Money dailyRate_;
    RestroomState state_{RestroomState::DISPONIBLE};
    bool deleted_{false};
};

}  // namespace qbgotec
