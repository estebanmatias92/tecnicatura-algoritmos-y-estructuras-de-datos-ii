#include <gtest/gtest.h>

#include "domain/Client.hpp"
#include "domain/DomainError.hpp"

using namespace qbgotec;

TEST(ClientTest, CreatesAndEdits) {
    Client client(1, "Acme", Contact(Channel::WhatsApp, "+5491155550001"));
    EXPECT_EQ(client.name(), "Acme");
    EXPECT_EQ(client.contact().channel(), Channel::WhatsApp);

    client.rename("Acme SA");
    client.changeContact(Contact(Channel::Instagram, "acme.sa"));
    EXPECT_EQ(client.name(), "Acme SA");
    EXPECT_EQ(client.contact().address(), "acme.sa");
}

TEST(ClientTest, RejectsEmptyName) {
    EXPECT_THROW(Client(1, "   ", Contact(Channel::WhatsApp, "+5491155550001")),
                 DomainError);
}

TEST(ClientTest, RejectsEmptyNameOnRename) {
    Client client(1, "Acme", Contact(Channel::WhatsApp, "+5491155550001"));
    EXPECT_THROW(client.rename(""), DomainError);
    EXPECT_EQ(client.name(), "Acme");
}

TEST(ClientTest, MarksDeleted) {
    Client client(1, "Acme", Contact(Channel::WhatsApp, "+5491155550001"));
    EXPECT_FALSE(client.isDeleted());
    client.markDeleted();
    EXPECT_TRUE(client.isDeleted());
}
