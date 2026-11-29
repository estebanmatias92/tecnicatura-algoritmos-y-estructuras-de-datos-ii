#pragma once

#include <memory>
#include <string>
#include <vector>

#include "ports/Repositories.hpp"

namespace qbgotec {

class InMemoryClientRepository : public ClientRepository {
public:
    Client& add(std::string name, Contact contact) override;
    Client* find(int id) override;
    const Client* find(int id) const override;
    std::vector<Client*> all() override;
    std::vector<Client*> active() override;
    int nextId() const override { return nextId_; }

private:
    std::vector<std::unique_ptr<Client>> items_;
    int nextId_{1};
};

class InMemoryRestroomRepository : public RestroomRepository {
public:
    PortableRestroom& add(std::string code, Money dailyRate) override;
    PortableRestroom* find(int id) override;
    const PortableRestroom* find(int id) const override;
    std::vector<PortableRestroom*> all() override;
    std::vector<PortableRestroom*> active() override;
    bool codeExists(const std::string& code, int exceptId = 0) const override;
    int nextId() const override { return nextId_; }

private:
    std::vector<std::unique_ptr<PortableRestroom>> items_;
    int nextId_{1};
};

class InMemoryRentalRepository : public RentalRepository {
public:
    Rental& add(std::unique_ptr<Rental> rental) override;
    Rental* find(int id) override;
    const Rental* find(int id) const override;
    std::vector<Rental*> all() override;
    bool hasActiveForClient(int clientId) const override;
    bool hasActiveForRestroom(int restroomId) const override;
    int nextId() const override { return nextId_; }

private:
    std::vector<std::unique_ptr<Rental>> items_;
    int nextId_{1};
};

class InMemoryInvoiceRepository : public InvoiceRepository {
public:
    Invoice& add(int rentalId, Date issuedOn, Money total) override;
    Invoice* find(int id) override;
    Invoice* findByNumber(const std::string& number) override;
    Invoice* findByRental(int rentalId) override;
    std::vector<Invoice*> all() override;
    int nextId() const override { return nextId_; }

private:
    std::vector<std::unique_ptr<Invoice>> items_;
    int nextId_{1};
};

}  // namespace qbgotec
