#include "Repositories.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace qbgotec {

Client& ClientRepository::add(std::string name, Contact contact) {
    items_.push_back(std::make_unique<Client>(nextId_++, std::move(name), std::move(contact)));
    return *items_.back();
}

Client* ClientRepository::find(int id) {
    for (const auto& client : items_) {
        if (client->id() == id) {
            return client.get();
        }
    }
    return nullptr;
}

const Client* ClientRepository::find(int id) const {
    for (const auto& client : items_) {
        if (client->id() == id) {
            return client.get();
        }
    }
    return nullptr;
}

std::vector<Client*> ClientRepository::all() {
    std::vector<Client*> result;
    result.reserve(items_.size());
    for (const auto& client : items_) {
        result.push_back(client.get());
    }
    return result;
}

std::vector<Client*> ClientRepository::active() {
    std::vector<Client*> result;
    for (const auto& client : items_) {
        if (!client->isDeleted()) {
            result.push_back(client.get());
        }
    }
    return result;
}

PortableRestroom& RestroomRepository::add(std::string code, Money dailyRate) {
    items_.push_back(
        std::make_unique<PortableRestroom>(nextId_++, std::move(code), dailyRate));
    return *items_.back();
}

PortableRestroom* RestroomRepository::find(int id) {
    for (const auto& restroom : items_) {
        if (restroom->id() == id) {
            return restroom.get();
        }
    }
    return nullptr;
}

const PortableRestroom* RestroomRepository::find(int id) const {
    for (const auto& restroom : items_) {
        if (restroom->id() == id) {
            return restroom.get();
        }
    }
    return nullptr;
}

std::vector<PortableRestroom*> RestroomRepository::all() {
    std::vector<PortableRestroom*> result;
    result.reserve(items_.size());
    for (const auto& restroom : items_) {
        result.push_back(restroom.get());
    }
    return result;
}

std::vector<PortableRestroom*> RestroomRepository::active() {
    std::vector<PortableRestroom*> result;
    for (const auto& restroom : items_) {
        if (!restroom->isDeleted()) {
            result.push_back(restroom.get());
        }
    }
    return result;
}

bool RestroomRepository::codeExists(const std::string& code, int exceptId) const {
    for (const auto& restroom : items_) {
        if (!restroom->isDeleted() && restroom->id() != exceptId &&
            restroom->code() == code) {
            return true;
        }
    }
    return false;
}

Rental& RentalRepository::add(std::unique_ptr<Rental> rental) {
    items_.push_back(std::move(rental));
    ++nextId_;
    return *items_.back();
}

Rental* RentalRepository::find(int id) {
    for (const auto& rental : items_) {
        if (rental->id() == id) {
            return rental.get();
        }
    }
    return nullptr;
}

const Rental* RentalRepository::find(int id) const {
    for (const auto& rental : items_) {
        if (rental->id() == id) {
            return rental.get();
        }
    }
    return nullptr;
}

std::vector<Rental*> RentalRepository::all() {
    std::vector<Rental*> result;
    result.reserve(items_.size());
    for (const auto& rental : items_) {
        result.push_back(rental.get());
    }
    return result;
}

bool RentalRepository::hasActiveForClient(int clientId) const {
    for (const auto& rental : items_) {
        if (rental->client().id() != clientId) {
            continue;
        }
        if (rental->status() == RentalStatus::PENDIENTE ||
            rental->status() == RentalStatus::VIGENTE) {
            return true;
        }
    }
    return false;
}

bool RentalRepository::hasActiveForRestroom(int restroomId) const {
    for (const auto& rental : items_) {
        if (rental->status() != RentalStatus::PENDIENTE &&
            rental->status() != RentalStatus::VIGENTE) {
            continue;
        }
        for (const PortableRestroom* restroom : rental->restrooms()) {
            if (restroom->id() == restroomId) {
                return true;
            }
        }
    }
    return false;
}

Invoice& InvoiceRepository::add(int rentalId, Date issuedOn, Money total) {
    const int id = nextId_++;
    std::ostringstream number;
    number << 'F' << '-' << std::setfill('0') << std::setw(4) << id;
    items_.push_back(
        std::make_unique<Invoice>(id, number.str(), rentalId, issuedOn, total));
    return *items_.back();
}

Invoice* InvoiceRepository::find(int id) {
    for (const auto& invoice : items_) {
        if (invoice->id() == id) {
            return invoice.get();
        }
    }
    return nullptr;
}

Invoice* InvoiceRepository::findByNumber(const std::string& number) {
    for (const auto& invoice : items_) {
        if (invoice->number() == number) {
            return invoice.get();
        }
    }
    return nullptr;
}

Invoice* InvoiceRepository::findByRental(int rentalId) {
    for (const auto& invoice : items_) {
        if (invoice->rentalId() == rentalId) {
            return invoice.get();
        }
    }
    return nullptr;
}

std::vector<Invoice*> InvoiceRepository::all() {
    std::vector<Invoice*> result;
    result.reserve(items_.size());
    for (const auto& invoice : items_) {
        result.push_back(invoice.get());
    }
    return result;
}

}  // namespace qbgotec
