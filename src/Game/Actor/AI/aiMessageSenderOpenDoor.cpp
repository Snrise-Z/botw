#include "Game/Actor/AI/aiMessageSenderOpenDoor.h"

namespace uking::ai {

MessageSenderOpenDoor::~MessageSenderOpenDoor() = default;

void* MessageSenderOpenDoor::getUserData() {
    return &mDoorLink;
}

}  // namespace uking::ai
