#pragma once

#include <string>
#include <vector>

#include "ports/Logger.hpp"
#include "domain/PortableRestroom.hpp"
#include "ports/Repositories.hpp"

namespace qbgotec {

class RestroomService {
public:
    RestroomService(RestroomRepository& restrooms, RentalRepository& rentals, Logger& logger);

    PortableRestroom& create(const std::string& code, const Money& dailyRate);
    void update(int id, const std::string& code, const Money& dailyRate);
    void remove(int id);
    std::vector<PortableRestroom*> list();

private:
    RestroomRepository& restrooms_;
    RentalRepository& rentals_;
    Logger& logger_;
};

}  // namespace qbgotec
