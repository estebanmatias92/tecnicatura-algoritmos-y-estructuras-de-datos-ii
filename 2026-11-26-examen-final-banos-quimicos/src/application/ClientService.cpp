#include "application/ClientService.hpp"

#include "domain/DomainError.hpp"
#include "shared/MessageCatalog.hpp"

namespace qbgotec {

ClientService::ClientService(ClientRepository& clients, RentalRepository& rentals,
                             Logger& logger)
    : clients_(clients), rentals_(rentals), logger_(logger) {}

Client& ClientService::create(const std::string& name, const Contact& contact) {
    Client& client = clients_.add(name, contact);
    logger_.log("MSG-002 " + messageText("MSG-002") + " id=" +
                std::to_string(client.id()));
    return client;
}

void ClientService::update(int id, const std::string& name, const Contact& contact) {
    Client* client = clients_.find(id);
    if (client == nullptr || client->isDeleted()) {
        throw DomainError("MSG-024");
    }
    client->rename(name);
    client->changeContact(contact);
    logger_.log("MSG-003 " + messageText("MSG-003") + " id=" + std::to_string(id));
}

void ClientService::remove(int id) {
    Client* client = clients_.find(id);
    if (client == nullptr || client->isDeleted()) {
        throw DomainError("MSG-024");
    }
    if (rentals_.hasActiveForClient(id)) {
        throw DomainError("MSG-035");
    }
    client->markDeleted();
    logger_.log("MSG-004 " + messageText("MSG-004") + " id=" + std::to_string(id));
}

std::vector<Client*> ClientService::list() {
    return clients_.active();
}

}  // namespace qbgotec
