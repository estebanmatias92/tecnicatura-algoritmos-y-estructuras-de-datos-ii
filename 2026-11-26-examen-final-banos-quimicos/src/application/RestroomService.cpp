#include "application/RestroomService.hpp"

#include "domain/DomainError.hpp"
#include "shared/MessageCatalog.hpp"
#include "shared/Text.hpp"

namespace qbgotec {

RestroomService::RestroomService(RestroomRepository& restrooms,
                                 RentalRepository& rentals, Logger& logger)
    : restrooms_(restrooms), rentals_(rentals), logger_(logger) {}

PortableRestroom& RestroomService::create(const std::string& code,
                                          const Money& dailyRate) {
    const std::string value = trim(code);
    if (value.empty() || restrooms_.codeExists(value)) {
        throw DomainError("MSG-022");
    }
    if (!dailyRate.isPositive()) {
        throw DomainError("MSG-023");
    }
    PortableRestroom& restroom = restrooms_.add(value, dailyRate);
    logger_.log("MSG-005 " + messageText("MSG-005") + " id=" +
                std::to_string(restroom.id()));
    return restroom;
}

void RestroomService::update(int id, const std::string& code,
                             const Money& dailyRate) {
    PortableRestroom* restroom = restrooms_.find(id);
    if (restroom == nullptr || restroom->isDeleted()) {
        throw DomainError("MSG-025");
    }
    const std::string value = trim(code);
    if (value.empty() || restrooms_.codeExists(value, id)) {
        throw DomainError("MSG-022");
    }
    if (!dailyRate.isPositive()) {
        throw DomainError("MSG-023");
    }
    restroom->changeCode(value);
    restroom->changeDailyRate(dailyRate);
    logger_.log("MSG-006 " + messageText("MSG-006") + " id=" + std::to_string(id));
}

void RestroomService::remove(int id) {
    PortableRestroom* restroom = restrooms_.find(id);
    if (restroom == nullptr || restroom->isDeleted()) {
        throw DomainError("MSG-025");
    }
    if (restroom->state() == RestroomState::RESERVADO ||
        rentals_.hasActiveForRestroom(id)) {
        throw DomainError("MSG-036");
    }
    restroom->markDeleted();
    logger_.log("MSG-007 " + messageText("MSG-007") + " id=" + std::to_string(id));
}

std::vector<PortableRestroom*> RestroomService::list() {
    return restrooms_.active();
}

}  // namespace qbgotec
