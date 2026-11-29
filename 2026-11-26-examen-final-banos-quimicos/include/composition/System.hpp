#pragma once

#include <memory>
#include <ostream>

#include "application/ClientService.hpp"
#include "adapters/Channels.hpp"
#include "adapters/ChannelMessageFactory.hpp"
#include "ports/Clock.hpp"
#include "adapters/FileLogger.hpp"
#include "adapters/InMemoryRepositories.hpp"
#include "application/InvoiceService.hpp"
#include "ports/Logger.hpp"
#include "adapters/LoggingMessage.hpp"
#include "ports/MessageFactory.hpp"
#include "ports/Repositories.hpp"
#include "application/RestroomService.hpp"
#include "application/RentalService.hpp"
#include "application/Scheduler.hpp"
#include "adapters/SimulatedClock.hpp"

namespace qbgotec {

class System {
public:
    System(SimulatedClock& clock, std::unique_ptr<Logger> actionLogger,
           std::unique_ptr<Logger> messageLogger, std::ostream& channelOut);

    SimulatedClock& clock() { return clock_; }
    ClientRepository& clients() { return clients_; }
    RestroomRepository& restrooms() { return restrooms_; }
    RentalRepository& rentals() { return rentals_; }
    InvoiceRepository& invoices() { return invoices_; }
    ClientService& clientService() { return clientService_; }
    RestroomService& restroomService() { return restroomService_; }
    RentalService& rentalService() { return rentalService_; }
    InvoiceService& invoiceService() { return invoiceService_; }
    Scheduler& scheduler() { return scheduler_; }

private:
    SimulatedClock& clock_;
    std::unique_ptr<Logger> actionLogger_;
    std::unique_ptr<Logger> messageLogger_;
    InMemoryClientRepository clients_;
    InMemoryRestroomRepository restrooms_;
    InMemoryRentalRepository rentals_;
    InMemoryInvoiceRepository invoices_;
    ConsoleChannel whatsapp_;
    ConsoleChannel facebook_;
    ConsoleChannel instagram_;
    LoggingMessage loggingWhatsapp_;
    LoggingMessage loggingFacebook_;
    LoggingMessage loggingInstagram_;
    ChannelMessageFactory factory_;
    InvoiceService invoiceService_;
    RentalService rentalService_;
    Scheduler scheduler_;
    ClientService clientService_;
    RestroomService restroomService_;
};

}  // namespace qbgotec
