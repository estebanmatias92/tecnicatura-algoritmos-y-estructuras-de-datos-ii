#include <gtest/gtest.h>

#include "application/Seeder.hpp"
#include "support/system_fixture.hpp"
#include "support/test_support.hpp"

using namespace qbgotec;
using namespace qbgotec::test;

namespace {

Seeder seederFor(SystemFixture& fixture) {
    return Seeder(fixture.system->clientService(),
                  fixture.system->restroomService(),
                  fixture.system->rentalService(), fixture.clock);
}

}  // namespace

TEST(SeederTest, PopulatesClientsRestroomsRentalAndInvoice) {
    SystemFixture fixture;

    seederFor(fixture).apply(makeDemoFixture());

    EXPECT_EQ(fixture.system->clientService().list().size(), 3u);
    EXPECT_EQ(fixture.system->restroomService().list().size(), 3u);

    const auto rentals = fixture.system->rentalService().list();
    ASSERT_EQ(rentals.size(), 1u);
    EXPECT_EQ(rentals[0]->status(), RentalStatus::PENDIENTE);
    EXPECT_EQ(rentals[0]->restrooms().size(), 2u);
    EXPECT_EQ(fixture.system->invoiceService().list().size(), 1u);

    EXPECT_TRUE(fixture.action->contains("MSG-002"));
    EXPECT_TRUE(fixture.action->contains("MSG-005"));
    EXPECT_TRUE(fixture.action->contains("MSG-010"));
    EXPECT_TRUE(fixture.messages->contains("InvoiceNotice"));
}

TEST(SeederTest, LeavesOneRestroomAvailable) {
    SystemFixture fixture;

    seederFor(fixture).apply(makeDemoFixture());

    int available = 0;
    for (const PortableRestroom* restroom :
         fixture.system->restroomService().list()) {
        if (restroom->state() == RestroomState::DISPONIBLE) {
            ++available;
        }
    }
    EXPECT_EQ(available, 1);
}

TEST(SeederTest, DatesAreRelativeToSimulatedToday) {
    SystemFixture fixture;

    seederFor(fixture).apply(makeDemoFixture());

    const auto rentals = fixture.system->rentalService().list();
    ASSERT_EQ(rentals.size(), 1u);
    EXPECT_EQ(rentals[0]->desde(), fixture.clock.today().addDays(2));
    EXPECT_EQ(rentals[0]->hasta(), fixture.clock.today().addDays(4));
}

TEST(SeederTest, RejectsInvalidClientIndex) {
    SystemFixture fixture;
    DemoFixture invalid = makeDemoFixture();
    invalid.rental.clientIndex = 99;

    expectCode([&fixture, &invalid] { seederFor(fixture).apply(invalid); },
               "MSG-050");
    EXPECT_TRUE(fixture.system->clientService().list().empty());
}
