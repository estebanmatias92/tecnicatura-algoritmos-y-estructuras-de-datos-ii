#pragma once

#include <memory>
#include <string>
#include <vector>

#include "domain/Client.hpp"
#include "domain/Invoice.hpp"
#include "domain/PortableRestroom.hpp"
#include "domain/Rental.hpp"

namespace qbgotec {

class ClientRepository {
public:
    virtual ~ClientRepository() = default;
    virtual Client& add(std::string name, Contact contact) = 0;
    virtual Client* find(int id) = 0;
    virtual const Client* find(int id) const = 0;
    virtual std::vector<Client*> all() = 0;
    virtual std::vector<Client*> active() = 0;
    virtual int nextId() const = 0;
};

class RestroomRepository {
public:
    virtual ~RestroomRepository() = default;
    virtual PortableRestroom& add(std::string code, Money dailyRate) = 0;
    virtual PortableRestroom* find(int id) = 0;
    virtual const PortableRestroom* find(int id) const = 0;
    virtual std::vector<PortableRestroom*> all() = 0;
    virtual std::vector<PortableRestroom*> active() = 0;
    virtual bool codeExists(const std::string& code, int exceptId = 0) const = 0;
    virtual int nextId() const = 0;
};

class RentalRepository {
public:
    virtual ~RentalRepository() = default;
    virtual Rental& add(std::unique_ptr<Rental> rental) = 0;
    virtual Rental* find(int id) = 0;
    virtual const Rental* find(int id) const = 0;
    virtual std::vector<Rental*> all() = 0;
    virtual bool hasActiveForClient(int clientId) const = 0;
    virtual bool hasActiveForRestroom(int restroomId) const = 0;
    virtual int nextId() const = 0;
};

class InvoiceRepository {
public:
    virtual ~InvoiceRepository() = default;
    virtual Invoice& add(int rentalId, Date issuedOn, Money total) = 0;
    virtual Invoice* find(int id) = 0;
    virtual Invoice* findByNumber(const std::string& number) = 0;
    virtual Invoice* findByRental(int rentalId) = 0;
    virtual std::vector<Invoice*> all() = 0;
    virtual int nextId() const = 0;
};

}  // namespace qbgotec
