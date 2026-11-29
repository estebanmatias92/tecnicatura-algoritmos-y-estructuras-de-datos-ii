#pragma once

#include <functional>
#include <istream>
#include <memory>
#include <ostream>
#include <string>
#include <vector>

#include "System.hpp"

namespace qbgotec {

class App {
public:
    using NowFunction = std::function<long long()>;

    App(std::istream& in, std::ostream& out);
    App(std::istream& in, std::ostream& out, System& system,
        NowFunction now = defaultNow);

    int run();

    static long long defaultNow();

private:
    void updateTimer();
    void showMainMenu();
    void clientsMenu();
    void restroomsMenu();
    void rentalsMenu();
    void invoicesMenu();
    void timeMenu();

    void handleMain(int option);
    void handleClientOption(int option);
    void handleRestroomOption(int option);
    void handleRentalOption(int option);
    void handleInvoiceOption(int option);

    std::string readLine();
    int readInt();
    std::vector<int> readIdList();
    void printError(const std::string& code);

    void printClient(const Client& client);
    void printRestroom(const PortableRestroom& restroom);
    void printRental(const Rental& rental);
    void printInvoiceSummary(const Invoice& invoice);
    void printInvoiceDetail(const Invoice& invoice);

    std::unique_ptr<SimulatedClock> ownedClock_;
    std::unique_ptr<Logger> ownedActionLogger_;
    std::unique_ptr<Logger> ownedMessageLogger_;
    std::unique_ptr<System> ownedSystem_;
    System* system_;
    std::istream& in_;
    std::ostream& out_;
    NowFunction now_;
    bool running_{true};
    bool eof_{false};
};

}  // namespace qbgotec
