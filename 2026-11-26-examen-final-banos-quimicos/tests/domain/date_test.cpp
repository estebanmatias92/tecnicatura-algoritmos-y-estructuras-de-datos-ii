#include <gtest/gtest.h>

#include "domain/Date.hpp"
#include "domain/DomainError.hpp"

using namespace qbgotec;

TEST(DateTest, ParsesAndFormats) {
    EXPECT_EQ(Date::parse("2026-11-28").toString(), "2026-11-28");
}

TEST(DateTest, AcceptsLeapDayAndRejectsInvalidDay) {
    EXPECT_NO_THROW(Date::parse("2028-02-29"));
    EXPECT_THROW(Date::parse("2027-02-29"), DomainError);
}

TEST(DateTest, RejectsInvalidFormatAndMonth) {
    EXPECT_THROW(Date::parse("28/11/2026"), DomainError);
    EXPECT_THROW(Date::parse("2026-13-01"), DomainError);
    EXPECT_THROW(Date::parse("2026-11-32"), DomainError);
}

TEST(DateTest, AddsDaysAcrossMonthAndYear) {
    EXPECT_EQ(Date(2026, 11, 30).addDays(1).toString(), "2026-12-01");
    EXPECT_EQ(Date(2026, 12, 31).addDays(1).toString(), "2027-01-01");
    EXPECT_EQ(Date(2026, 1, 1).addDays(-1).toString(), "2025-12-31");
}

TEST(DateTest, ComputesDayDifference) {
    EXPECT_EQ(Date(2026, 12, 1).daysUntil(Date(2026, 12, 3)), 2);
    EXPECT_EQ(Date(2026, 12, 3).daysUntil(Date(2026, 12, 1)), -2);
}

TEST(DateTest, Compares) {
    EXPECT_TRUE(Date(2026, 12, 1) < Date(2026, 12, 2));
    EXPECT_TRUE(Date(2026, 12, 2) <= Date(2026, 12, 2));
    EXPECT_TRUE(Date(2026, 12, 3) > Date(2026, 12, 2));
}
