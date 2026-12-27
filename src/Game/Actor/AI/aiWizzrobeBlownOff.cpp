#include "Game/Actor/AI/aiWizzrobeBlownOff.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

WizzrobeBlownOff::WizzrobeBlownOff(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WizzrobeBlownOff::~WizzrobeBlownOff() = default;

bool WizzrobeBlownOff::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WizzrobeBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    mHasTriedChanceGetUp = false;
    mFrozenDuringChanceTime = false;
    changeChild("ふっとび", params);
}

void WizzrobeBlownOff::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->setMtxTranslation(sead::Vector3f::zero);
}

// NON_MATCHING: the compiler masks the child's result at the common return instead of branching
// on it to reuse the parent's true and false paths.
bool WizzrobeBlownOff::isFinished() const {
    if (ksys::act::ai::Ai::isFinished())
        return true;
    if (isCurrentChild("起き上がり") || isCurrentChild("チャンスタイム"))
        return getCurrentChild()->isFinished();
    return false;
}

// NON_MATCHING: the compiler masks the child's result at the common return instead of branching
// on it to reuse the parent's true and false paths.
bool WizzrobeBlownOff::isFailed() const {
    if (ksys::act::ai::Ai::isFailed())
        return true;
    if (isCurrentChild("起き上がり") || isCurrentChild("チャンスタイム"))
        return getCurrentChild()->isFailed();
    return false;
}

void WizzrobeBlownOff::loadParams_() {
    getStaticParam(&mDrownDepth_s, "DrownDepth");
    getStaticParam(&mIsForceGetUp_s, "IsForceGetUp");
}

}  // namespace uking::ai
