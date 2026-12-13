#include "Game/Actor/Action/actionMessageSenderPullOut.h"

namespace uking::action {

MessageSenderPullOut::MessageSenderPullOut(ksys::act::Actor& actor)
    : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

void* MessageSenderPullOut::getUserData() {
    return &mProcLink;
}

}  // namespace uking::action
