#include <gtest/gtest.h>

#include "domain/DomainError.hpp"
#include "domain/Money.hpp"

using namespace qbgotec;

TEST(MoneyTest, ParsesDotsAndCommas) {
    EXPECT_EQ(Money::parse("15000.00").cents(), 1500000);
    EXPECT_EQ(Money::parse("15000,50").cents(), 1500050);
    EXPECT_EQ(Money::parse("15000").cents(), 1500000);
}

TEST(MoneyTest, FormatsWithTwoDecimals) {
    EXPECT_EQ(Money::fromCents(10500000).toString(), "105000.00");
    EXPECT_EQ(Money::fromCents(5).toString(), "0.05");
    EXPECT_EQ(Money::fromCents(0).toString(), "0.00");
}

TEST(MoneyTest, RejectsNonPositiveAndMalformed) {
    EXPECT_THROW(Money::parse("0"), DomainError);
    EXPECT_THROW(Money::parse("-1"), DomainError);
    EXPECT_THROW(Money::parse("abc"), DomainError);
    EXPECT_THROW(Money::parse("1.234"), DomainError);
}

TEST(MoneyTest, AddsAndMultiplies) {
    EXPECT_EQ((Money::fromCents(100) + Money::fromCents(250)).cents(), 350);
    EXPECT_EQ((Money::fromCents(100) * 3).cents(), 300);
}
