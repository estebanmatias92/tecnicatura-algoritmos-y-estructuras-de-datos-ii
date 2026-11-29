#pragma once

#include <string>
#include <vector>

#include "domain/Client.hpp"
#include "ports/Logger.hpp"
#include "ports/Repositories.hpp"

namespace qbgotec {

class ClientService {
public:
    ClientService(ClientRepository& clients, RentalRepository& rentals, Logger& logger);

    Client& create(const std::string& name, const Contact& contact);
    void update(int id, const std::string& name, const Contact& contact);
    void remove(int id);
    std::vector<Client*> list();

private:
    ClientRepository& clients_;
    RentalRepository& rentals_;
    Logger& logger_;
};

}  // namespace qbgotec
