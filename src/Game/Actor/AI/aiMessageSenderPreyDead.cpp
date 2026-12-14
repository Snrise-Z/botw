#include "Game/Actor/AI/aiMessageSenderPreyDead.h"

namespace uking::ai {

void* MessageSenderPreyDead::getUserData() {
    return &mPayload;
}

}  // namespace uking::ai
