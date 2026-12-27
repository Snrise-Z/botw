#include "Game/Actor/AI/aiGanonShockRoot.h"

#include "Game/Actor/actLastBoss.h"

namespace uking::ai {

GanonShockRoot::GanonShockRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonShockRoot::~GanonShockRoot() = default;

bool GanonShockRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GanonShockRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("ショック", nullptr);

    auto* boss = sead::DynamicCast<uking::act::LastBoss>(mActor);
    if (boss && boss->mStateFlags.isOnBit(1)) {
        if (*mIsGuardJust_s)
            boss->mStateFlags.setBit(11);
        else
            boss->mStateFlags.setBit(10);
        if (boss->mStateFlags.isOnBit(2))
            boss->mStateFlags.resetBit(2);
        boss->setGuardJust(false);
        boss->update();
    }
    mFlags.reset(Flag::Changeable);
}

void GanonShockRoot::leave_() {
    auto* boss = sead::DynamicCast<uking::act::LastBoss>(mActor);
    if (!boss || !boss->mStateFlags.isOnBit(1))
        return;

    if (*mIsGuardJust_s)
        boss->mStateFlags.resetBit(11);
    else
        boss->mStateFlags.resetBit(10);
    if (!boss->mStateFlags.isOnBit(2))
        boss->mStateFlags.setBit(2);
    boss->setGuardJust(true);
    if (!*mIsDoRecoverAction_s)
        boss->playBarrierOnAS();
}

void GanonShockRoot::loadParams_() {
    getStaticParam(&mIsDoRecoverAction_s, "IsDoRecoverAction");
    getStaticParam(&mIsGuardJust_s, "IsGuardJust");
}

}  // namespace uking::ai
