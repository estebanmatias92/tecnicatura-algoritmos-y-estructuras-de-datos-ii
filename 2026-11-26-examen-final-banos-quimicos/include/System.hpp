#pragma once

#include <memory>
#include <ostream>

#include "ClientService.hpp"
#include "Channels.hpp"
#include "Clock.hpp"
#include "FileLogger.hpp"
#include "InvoiceService.hpp"
#include "Logger.hpp"
#include "LoggingMessage.hpp"
#include "MessageFactory.hpp"
#include "Repositories.hpp"
#include "RestroomService.hpp"
#include "RentalService.hpp"
#include "Scheduler.hpp"
#include "SimulatedClock.hpp"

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
    ClientRepository clients_;
    RestroomRepository restrooms_;
    RentalRepository rentals_;
    InvoiceRepository invoices_;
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
