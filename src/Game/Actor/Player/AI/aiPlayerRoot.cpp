#include "Game/Actor/Player/AI/aiPlayerRoot.h"

namespace uking::ai {

PlayerRoot::PlayerRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void PlayerRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (hasPendingChildChange())
        changeChild(mPendingChildIdx);
    else
        changeChild("Normal");
}

void PlayerRoot::calc_() {
    if (hasPendingChildChange())
        changeChild(mPendingChildIdx);
}

bool PlayerRoot::isChangeable() const {
    return false;
}

}  // namespace uking::ai
