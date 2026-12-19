#include "Game/Actor/Player/Action/actionPlayerDestinationTurnWithAnim.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerDestinationTurnWithAnim::PlayerDestinationTurnWithAnim(const InitArg& arg)
    : PlayerDestinationTurn(arg) {}

PlayerDestinationTurnWithAnim::~PlayerDestinationTurnWithAnim() = default;

bool PlayerDestinationTurnWithAnim::init_(sead::Heap* heap) {
    return PlayerDestinationTurn::init_(heap);
}

void PlayerDestinationTurnWithAnim::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerDestinationTurn::enter_(params);
}

void PlayerDestinationTurnWithAnim::leave_() {
    PlayerDestinationTurn::leave_();
}

void PlayerDestinationTurnWithAnim::loadParams_() {
    PlayerDestinationTurn::loadParams_();
    getDynamicParam(&mIsWaitASFinish_d, "IsWaitASFinish");
    getDynamicParam(&mUsePartBind_d, "UsePartBind");
    getDynamicParam(&mASName_d, "ASName");
}

void PlayerDestinationTurnWithAnim::calc_() {
    PlayerDestinationTurn::calc_();
}

// NON_MATCHING: codegen only. The original pairs the callee-saved registers in the prologue and
// epilogue and keeps the address of mActor in one of them instead of reloading it, and it sets up
// the arguments of the goLimpFromHeadShotMaybe call in a different order. Every call is made at
// the same point and with the same arguments.
void PlayerDestinationTurnWithAnim::updateAnimation() {
    // The "GrabPut" animation puts the player in the limp state of the pouch screen.
    if (mASName_d == "GrabPut")
        mActor->getASList()->goLimpFromHeadShotMaybe(49, sead::SafeString("Pouch"), 0);

    if (usesPartBind()) {
        mActor->getASList()->startAnimationMaybe(-1.0f, -1.0f, mASName_d.cstr(), 0, 0, true);
        return;
    }

    const char* as_name = mASName_d.cstr();
    if (mActor->getASList()->getCurrentASName(0, 0) == as_name)
        return;

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->switchToAnimSequenceMaybe(mASName_d.cstr(), true, -1.0f);
    player->playFaceAS(mASName_d.cstr());
}

bool PlayerDestinationTurnWithAnim::isAnimFinished() const {
    if (*mIsWaitASFinish_d)
        return mActor->getASList()->isASFinished(0, 0);
    return true;
}

bool PlayerDestinationTurnWithAnim::usesPartBind() const {
    return *mUsePartBind_d;
}

}  // namespace uking::action
