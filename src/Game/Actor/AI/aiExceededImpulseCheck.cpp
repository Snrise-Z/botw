#include "Game/Actor/AI/aiExceededImpulseCheck.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actImpulseBaseProcLink.h"

namespace uking::ai {

ExceededImpulseCheck::ExceededImpulseCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ExceededImpulseCheck::~ExceededImpulseCheck() = default;

bool ExceededImpulseCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ExceededImpulseCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("オフ");
}

void ExceededImpulseCheck::calc_() {
    ksys::act::Actor* actor = getActor();
    if (!isCurrentChild("オフ"))
        return;

    auto* impulse = actor->getImpulseBaseProcLink();
    if (!impulse)
        return;

    if (impulse->mImpulse > 0.0f && impulse->mExceededImpulse > 0.0f)
        changeChild("オン");
}

void ExceededImpulseCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ExceededImpulseCheck::loadParams_() {}

}  // namespace uking::ai
