#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Client.hpp"
#include "Invoice.hpp"
#include "PortableRestroom.hpp"
#include "Rental.hpp"

namespace qbgotec {

class ClientRepository {
public:
    Client& add(std::string name, Contact contact);
    Client* find(int id);
    const Client* find(int id) const;
    std::vector<Client*> all();
    std::vector<Client*> active();
    int nextId() const { return nextId_; }

private:
    std::vector<std::unique_ptr<Client>> items_;
    int nextId_{1};
};

class RestroomRepository {
public:
    PortableRestroom& add(std::string code, Money dailyRate);
    PortableRestroom* find(int id);
    const PortableRestroom* find(int id) const;
    std::vector<PortableRestroom*> all();
    std::vector<PortableRestroom*> active();
    bool codeExists(const std::string& code, int exceptId = 0) const;
    int nextId() const { return nextId_; }

private:
    std::vector<std::unique_ptr<PortableRestroom>> items_;
    int nextId_{1};
};

class RentalRepository {
public:
    Rental& add(std::unique_ptr<Rental> rental);
    Rental* find(int id);
    const Rental* find(int id) const;
    std::vector<Rental*> all();
    bool hasActiveForClient(int clientId) const;
    bool hasActiveForRestroom(int restroomId) const;
    int nextId() const { return nextId_; }

private:
    std::vector<std::unique_ptr<Rental>> items_;
    int nextId_{1};
};

class InvoiceRepository {
public:
    Invoice& add(int rentalId, Date issuedOn, Money total);
    Invoice* find(int id);
    Invoice* findByNumber(const std::string& number);
    Invoice* findByRental(int rentalId);
    std::vector<Invoice*> all();
    int nextId() const { return nextId_; }

private:
    std::vector<std::unique_ptr<Invoice>> items_;
    int nextId_{1};
};

}  // namespace qbgotec
