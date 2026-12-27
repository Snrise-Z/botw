#include "Game/Actor/AI/aiMessageSenderOpenDoor.h"

namespace uking::ai {

void* MessageSenderOpenDoor::getUserData() {
    return &mRequester.mLink;
}

}  // namespace uking::ai
