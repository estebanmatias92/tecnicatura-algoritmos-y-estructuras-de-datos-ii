#include "adapters/InMemoryRepositories.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace qbgotec {

Client& InMemoryClientRepository::add(std::string name, Contact contact) {
    items_.push_back(std::make_unique<Client>(nextId_++, std::move(name), std::move(contact)));
    return *items_.back();
}

Client* InMemoryClientRepository::find(int id) {
    for (const auto& client : items_) {
        if (client->id() == id) {
            return client.get();
        }
    }
    return nullptr;
}

const Client* InMemoryClientRepository::find(int id) const {
    for (const auto& client : items_) {
        if (client->id() == id) {
            return client.get();
        }
    }
    return nullptr;
}

std::vector<Client*> InMemoryClientRepository::all() {
    std::vector<Client*> result;
    result.reserve(items_.size());
    for (const auto& client : items_) {
        result.push_back(client.get());
    }
    return result;
}

std::vector<Client*> InMemoryClientRepository::active() {
    std::vector<Client*> result;
    for (const auto& client : items_) {
        if (!client->isDeleted()) {
            result.push_back(client.get());
        }
    }
    return result;
}

PortableRestroom& InMemoryRestroomRepository::add(std::string code, Money dailyRate) {
    items_.push_back(
        std::make_unique<PortableRestroom>(nextId_++, std::move(code), dailyRate));
    return *items_.back();
}

PortableRestroom* InMemoryRestroomRepository::find(int id) {
    for (const auto& restroom : items_) {
        if (restroom->id() == id) {
            return restroom.get();
        }
    }
    return nullptr;
}

const PortableRestroom* InMemoryRestroomRepository::find(int id) const {
    for (const auto& restroom : items_) {
        if (restroom->id() == id) {
            return restroom.get();
        }
    }
    return nullptr;
}

std::vector<PortableRestroom*> InMemoryRestroomRepository::all() {
    std::vector<PortableRestroom*> result;
    result.reserve(items_.size());
    for (const auto& restroom : items_) {
        result.push_back(restroom.get());
    }
    return result;
}

std::vector<PortableRestroom*> InMemoryRestroomRepository::active() {
    std::vector<PortableRestroom*> result;
    for (const auto& restroom : items_) {
        if (!restroom->isDeleted()) {
            result.push_back(restroom.get());
        }
    }
    return result;
}

bool InMemoryRestroomRepository::codeExists(const std::string& code, int exceptId) const {
    for (const auto& restroom : items_) {
        if (!restroom->isDeleted() && restroom->id() != exceptId &&
            restroom->code() == code) {
            return true;
        }
    }
    return false;
}

Rental& InMemoryRentalRepository::add(std::unique_ptr<Rental> rental) {
    items_.push_back(std::move(rental));
    ++nextId_;
    return *items_.back();
}

Rental* InMemoryRentalRepository::find(int id) {
    for (const auto& rental : items_) {
        if (rental->id() == id) {
            return rental.get();
        }
    }
    return nullptr;
}

const Rental* InMemoryRentalRepository::find(int id) const {
    for (const auto& rental : items_) {
        if (rental->id() == id) {
            return rental.get();
        }
    }
    return nullptr;
}

std::vector<Rental*> InMemoryRentalRepository::all() {
    std::vector<Rental*> result;
    result.reserve(items_.size());
    for (const auto& rental : items_) {
        result.push_back(rental.get());
    }
    return result;
}

bool InMemoryRentalRepository::hasActiveForClient(int clientId) const {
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

bool InMemoryRentalRepository::hasActiveForRestroom(int restroomId) const {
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

Invoice& InMemoryInvoiceRepository::add(int rentalId, Date issuedOn, Money total) {
    const int id = nextId_++;
    std::ostringstream number;
    number << 'F' << '-' << std::setfill('0') << std::setw(4) << id;
    items_.push_back(
        std::make_unique<Invoice>(id, number.str(), rentalId, issuedOn, total));
    return *items_.back();
}

Invoice* InMemoryInvoiceRepository::find(int id) {
    for (const auto& invoice : items_) {
        if (invoice->id() == id) {
            return invoice.get();
        }
    }
    return nullptr;
}

Invoice* InMemoryInvoiceRepository::findByNumber(const std::string& number) {
    for (const auto& invoice : items_) {
        if (invoice->number() == number) {
            return invoice.get();
        }
    }
    return nullptr;
}

Invoice* InMemoryInvoiceRepository::findByRental(int rentalId) {
    for (const auto& invoice : items_) {
        if (invoice->rentalId() == rentalId) {
            return invoice.get();
        }
    }
    return nullptr;
}

std::vector<Invoice*> InMemoryInvoiceRepository::all() {
    std::vector<Invoice*> result;
    result.reserve(items_.size());
    for (const auto& invoice : items_) {
        result.push_back(invoice.get());
    }
    return result;
}

}  // namespace qbgotec
