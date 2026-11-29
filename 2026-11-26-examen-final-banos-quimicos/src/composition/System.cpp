#include "composition/System.hpp"

#include <utility>

namespace qbgotec {

System::System(SimulatedClock& clock, std::unique_ptr<Logger> actionLogger,
               std::unique_ptr<Logger> messageLogger, std::ostream& channelOut)
    : clock_(clock),
      actionLogger_(std::move(actionLogger)),
      messageLogger_(std::move(messageLogger)),
      whatsapp_("WhatsApp", channelOut),
      facebook_("Facebook", channelOut),
      instagram_("Instagram", channelOut),
      loggingWhatsapp_(whatsapp_, *messageLogger_),
      loggingFacebook_(facebook_, *messageLogger_),
      loggingInstagram_(instagram_, *messageLogger_),
      factory_(loggingWhatsapp_, loggingFacebook_, loggingInstagram_),
      invoiceService_(invoices_, *actionLogger_),
      rentalService_(clients_, restrooms_, rentals_, *actionLogger_, clock_,
                     factory_, invoiceService_),
      scheduler_(clock_, rentalService_),
      clientService_(clients_, rentals_, *actionLogger_),
      restroomService_(restrooms_, rentals_, *actionLogger_) {}

}  // namespace qbgotec
