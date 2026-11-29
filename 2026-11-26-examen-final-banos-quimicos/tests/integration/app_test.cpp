#include <gtest/gtest.h>

#include <algorithm>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "adapters/App.hpp"
#include "application/Seeder.hpp"
#include "support/system_fixture.hpp"

using namespace qbgotec;
using namespace qbgotec::test;

namespace {

struct AppResult {
    std::string output;
    std::vector<std::string> actions;
    std::vector<std::string> messages;
};

AppResult runApp(const std::string& script, DateSource& dates) {
    SystemFixture fixture;
    std::istringstream input(script);
    App app(input, fixture.out, *fixture.system, dates);
    app.run();
    return {fixture.out.str(), fixture.action->events, fixture.messages->events};
}

AppResult runApp(const std::string& script) {
    FakeDateSource dates(Date(2026, 11, 28));
    return runApp(script, dates);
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
    EXPECT_EQ(result.output.find("Tiempo"), std::string::npos);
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

TEST(AppTest, AdvancesClockFromDateSource) {
    FakeDateSource dates(Date(2026, 11, 30));
    const AppResult result = runApp("0\n", dates);

    EXPECT_NE(result.output.find("Fecha simulada: 2026-11-30"),
              std::string::npos);
    EXPECT_EQ(countOccurrences(result.output, "MSG-018"), 2);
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

TEST(AppTest, StartsEmptyWithoutFixture) {
    const AppResult result =
        runApp("1\n2\n0\n2\n2\n0\n3\n2\n0\n4\n1\n0\n0\n");

    EXPECT_NE(result.output.find("MSG-042"), std::string::npos);
    EXPECT_NE(result.output.find("MSG-043"), std::string::npos);
    EXPECT_NE(result.output.find("MSG-044"), std::string::npos);
    EXPECT_NE(result.output.find("MSG-045"), std::string::npos);
}

TEST(AppTest, AppliesFixtureOnDemand) {
    SystemFixture fixture;
    FakeDateSource dates(Date(2026, 11, 28));
    std::istringstream input("3\n2\n0\n0\n");
    App app(input, fixture.out, *fixture.system, dates);

    app.seedFrom(makeDemoFixture());
    app.run();

    EXPECT_NE(fixture.out.str().find("Hotel Costa"), std::string::npos);
    EXPECT_NE(fixture.out.str().find("F-0001"), std::string::npos);
}
