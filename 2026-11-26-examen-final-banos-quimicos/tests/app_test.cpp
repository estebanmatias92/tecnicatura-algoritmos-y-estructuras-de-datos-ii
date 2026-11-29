#include <gtest/gtest.h>

#include <algorithm>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "App.hpp"
#include "system_fixture.hpp"

using namespace qbgotec;
using namespace qbgotec::test;

namespace {

struct AppResult {
    std::string output;
    std::vector<std::string> actions;
    std::vector<std::string> messages;
};

AppResult runApp(const std::string& script,
                 App::NowFunction now = [] { return 0LL; }) {
    SystemFixture fixture;
    std::istringstream input(script);
    App app(input, fixture.out, *fixture.system, std::move(now));
    app.run();
    return {fixture.out.str(), fixture.action->events, fixture.messages->events};
}

int countOccurrences(const std::string& text, const std::string& needle) {
    int count = 0;
    size_t position = 0;
    while ((position = text.find(needle, position)) != std::string::npos) {
        ++count;
        position += needle.size();
    }
    return count;
}

const std::string setupRental =
    "1\n1\nAcme\n1\n+5491155550001\n0\n"
    "2\n1\nQR-001\n15000.00\n1\nQR-002\n20000.00\n0\n"
    "3\n1\n1\n1,2\n2026-12-01\n2026-12-03\nAv. Siempre Viva 742\n0\n";

}  // namespace

TEST(AppTest, ShowsMenuAndExits) {
    const AppResult result = runApp("0\n");
    EXPECT_NE(result.output.find("Fecha simulada: 2026-11-28"),
              std::string::npos);
    EXPECT_NE(result.output.find("Clientes"), std::string::npos);
    EXPECT_NE(result.output.find("Cubículos"), std::string::npos);
    EXPECT_NE(result.output.find("Alquileres"), std::string::npos);
    EXPECT_NE(result.output.find("Facturas"), std::string::npos);
    EXPECT_NE(result.output.find("Tiempo"), std::string::npos);
    EXPECT_NE(result.output.find("Salir"), std::string::npos);
}

TEST(AppTest, RejectsInvalidOption) {
    const AppResult result = runApp("9\n0\n");
    EXPECT_NE(result.output.find("MSG-039"), std::string::npos);
}

TEST(AppTest, CreatesClientAndLists) {
    const AppResult result =
        runApp("1\n1\nAcme\n1\n+5491155550001\n0\n1\n2\n0\n0\n");

    EXPECT_NE(result.output.find("MSG-002"), std::string::npos);
    EXPECT_NE(result.output.find("Acme"), std::string::npos);
    EXPECT_NE(result.output.find("WhatsApp: +5491155550001"),
              std::string::npos);
    EXPECT_TRUE(std::any_of(result.actions.begin(), result.actions.end(),
                            [](const std::string& event) {
                                return event.find("MSG-002") != std::string::npos;
                            }));
}

TEST(AppTest, RejectsEmptyClientName) {
    const AppResult result = runApp("1\n1\n   \n1\n+5491155550001\n0\n0\n");
    EXPECT_NE(result.output.find("MSG-020"), std::string::npos);
}

TEST(AppTest, CreatesRentalAndInvoice) {
    const AppResult result =
        runApp(setupRental + "3\n2\n0\n4\n1\n0\n0\n");

    EXPECT_NE(result.output.find("MSG-010"), std::string::npos);
    EXPECT_NE(result.output.find("Factura F-0001"), std::string::npos);
    EXPECT_NE(result.output.find("105000.00"), std::string::npos);
    EXPECT_NE(result.output.find("PENDIENTE"), std::string::npos);
    EXPECT_NE(result.output.find("QR-001, QR-002"), std::string::npos);
    EXPECT_NE(result.output.find("MSG-060"), std::string::npos);

    EXPECT_TRUE(std::any_of(result.actions.begin(), result.actions.end(),
                            [](const std::string& event) {
                                return event.find("MSG-010") != std::string::npos;
                            }));
    EXPECT_TRUE(std::any_of(result.messages.begin(), result.messages.end(),
                            [](const std::string& event) {
                                return event.find("InvoiceNotice") !=
                                       std::string::npos;
                            }));
}

TEST(AppTest, ShowsInvoiceDetail) {
    const AppResult result =
        runApp(setupRental + "4\n2\nF-0001\n0\n0\n");

    EXPECT_NE(result.output.find("Factura F-0001"), std::string::npos);
    EXPECT_NE(result.output.find("Total: ARS 105000.00"),
              std::string::npos);
    EXPECT_NE(result.output.find("Estado: PAID"), std::string::npos);
    EXPECT_NE(result.output.find("2026-12-01 -> 2026-12-03 (3 días)"),
              std::string::npos);
}

TEST(AppTest, CancelsAndRefunds) {
    const AppResult result =
        runApp(setupRental + "3\n4\n1\n0\n4\n1\n0\n0\n");

    EXPECT_NE(result.output.find("MSG-011"), std::string::npos);
    EXPECT_NE(result.output.find("REFUNDED"), std::string::npos);
    EXPECT_NE(result.output.find("reintegro total"), std::string::npos);
}

TEST(AppTest, TimerMenuHasNoManualAdvance) {
    const AppResult result = runApp("5\n3\n0\n0\n");

    EXPECT_NE(result.output.find("MSG-017"), std::string::npos);
    EXPECT_NE(result.output.find("DESACTIVADO"), std::string::npos);
    EXPECT_EQ(result.output.find("Avanzar"), std::string::npos);
    EXPECT_EQ(result.output.find("avanzar un día"), std::string::npos);
}

TEST(AppTest, TimerAdvancesWhenEnabled) {
    long long millis = 0;
    const AppResult result =
        runApp("5\n1\n3\n0\n0\n", [&millis] {
            millis += 1000;
            return millis;
        });

    EXPECT_NE(result.output.find("ACTIVADO"), std::string::npos);
    EXPECT_NE(result.output.find("2026-11-30"), std::string::npos);
    EXPECT_GE(countOccurrences(result.output, "MSG-018"), 2);
}

TEST(AppTest, LogsActionsAndMessages) {
    const AppResult result = runApp(setupRental + "0\n");

    EXPECT_TRUE(std::any_of(result.actions.begin(), result.actions.end(),
                            [](const std::string& event) {
                                return event.find("MSG-002") != std::string::npos;
                            }));
    EXPECT_TRUE(std::any_of(result.actions.begin(), result.actions.end(),
                            [](const std::string& event) {
                                return event.find("MSG-010") != std::string::npos;
                            }));
    EXPECT_TRUE(std::any_of(result.messages.begin(), result.messages.end(),
                            [](const std::string& event) {
                                return event.find("WhatsApp") != std::string::npos;
                            }));
}
