#include <gtest/gtest.h>

#include "domain/DomainError.hpp"
#include "domain/PortableRestroom.hpp"

using namespace qbgotec;

TEST(RestroomTest, ReservesAndReleases) {
    PortableRestroom restroom(1, "QR-001", Money::fromCents(1500000));
    EXPECT_EQ(restroom.state(), RestroomState::DISPONIBLE);
    restroom.reserve();
    EXPECT_EQ(restroom.state(), RestroomState::RESERVADO);
    restroom.release();
    EXPECT_EQ(restroom.state(), RestroomState::DISPONIBLE);
}

TEST(RestroomTest, RejectsDoubleReserve) {
    PortableRestroom restroom(1, "QR-001", Money::fromCents(1500000));
    restroom.reserve();
    EXPECT_THROW(restroom.reserve(), DomainError);
}

TEST(RestroomTest, RejectsDeleteWhenReserved) {
    PortableRestroom restroom(1, "QR-001", Money::fromCents(1500000));
    restroom.reserve();
    EXPECT_THROW(restroom.markDeleted(), DomainError);
    EXPECT_FALSE(restroom.isDeleted());
}

TEST(RestroomTest, RejectsInvalidRate) {
    EXPECT_THROW(PortableRestroom(1, "QR-001", Money::fromCents(0)), DomainError);
    PortableRestroom restroom(1, "QR-001", Money::fromCents(1500000));
    EXPECT_THROW(restroom.changeDailyRate(Money::fromCents(0)), DomainError);
}

TEST(RestroomTest, RejectsEmptyCode) {
    EXPECT_THROW(PortableRestroom(1, "  ", Money::fromCents(1500000)), DomainError);
    PortableRestroom restroom(1, "QR-001", Money::fromCents(1500000));
    EXPECT_THROW(restroom.changeCode(""), DomainError);
}
