#include "adapters/ChannelMessageFactory.hpp"

#include "domain/DomainError.hpp"

namespace qbgotec {

ChannelMessageFactory::ChannelMessageFactory(Message& whatsapp, Message& facebook,
                                             Message& instagram)
    : whatsapp_(whatsapp), facebook_(facebook), instagram_(instagram) {}

Message& ChannelMessageFactory::forContact(const Contact& contact) {
    switch (contact.channel()) {
        case Channel::WhatsApp:
            return whatsapp_;
        case Channel::Facebook:
            return facebook_;
        case Channel::Instagram:
            return instagram_;
    }
    throw DomainError("MSG-021");
}

}  // namespace qbgotec
