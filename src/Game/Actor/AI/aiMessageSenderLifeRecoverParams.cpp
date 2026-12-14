#include "Game/Actor/AI/aiMessageSenderLifeRecoverParams.h"

namespace uking::ai {

void* MessageSenderLifeRecoverParams::getUserData() {
    return &mParams;
}

}  // namespace uking::ai
