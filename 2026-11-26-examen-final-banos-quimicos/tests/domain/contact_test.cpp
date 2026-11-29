#include <gtest/gtest.h>

#include "domain/Contact.hpp"
#include "domain/DomainError.hpp"

using namespace qbgotec;

TEST(ContactTest, AcceptsValidWhatsApp) {
    EXPECT_NO_THROW(Contact(Channel::WhatsApp, "+5491155550001"));
    EXPECT_NO_THROW(Contact(Channel::WhatsApp, "5491155550001"));
}

TEST(ContactTest, RejectsInvalidWhatsApp) {
    EXPECT_THROW(Contact(Channel::WhatsApp, "abc"), DomainError);
    EXPECT_THROW(Contact(Channel::WhatsApp, "123"), DomainError);
    EXPECT_THROW(Contact(Channel::WhatsApp, "+54 911 5555"), DomainError);
}

TEST(ContactTest, AcceptsValidSocialUser) {
    EXPECT_NO_THROW(Contact(Channel::Facebook, "beta.sa"));
    EXPECT_NO_THROW(Contact(Channel::Instagram, "beta_sa"));
}

TEST(ContactTest, RejectsInvalidSocialUser) {
    EXPECT_THROW(Contact(Channel::Instagram, "beta sa"), DomainError);
    EXPECT_THROW(Contact(Channel::Facebook, ""), DomainError);
}

TEST(ContactTest, MapsChannelOption) {
    EXPECT_EQ(channelFromOption(1), Channel::WhatsApp);
    EXPECT_EQ(channelFromOption(2), Channel::Facebook);
    EXPECT_EQ(channelFromOption(3), Channel::Instagram);
    EXPECT_THROW(channelFromOption(9), DomainError);
}
