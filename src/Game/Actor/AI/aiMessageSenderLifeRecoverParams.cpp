#include "Game/Actor/AI/aiMessageSenderLifeRecoverParams.h"

namespace uking::ai {

void* MessageSenderLifeRecoverParams::getUserData() {
    return &mParams;
}

void MessageSenderLifeRecoverParams::setParams(const ksys::act::LifeRecoverParams& params) {
    mParams = params;
}

}  // namespace uking::ai
