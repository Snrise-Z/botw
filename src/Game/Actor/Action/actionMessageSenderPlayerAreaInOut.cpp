#include "Game/Actor/Action/actionMessageSenderPlayerAreaInOut.h"

namespace uking::action {

void MessageSenderPlayerAreaInOut::MessageData::set(const MessageData& other) {
    messageSet = other.messageSet;
    link = other.link;
}

}  // namespace uking::action
