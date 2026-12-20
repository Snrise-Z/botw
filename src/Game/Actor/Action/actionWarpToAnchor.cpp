#include "Game/Actor/Action/actionWarpToAnchor.h"

#include <cstring>
#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/NPC/actNpc.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

WarpToAnchor::WarpToAnchor(const InitArg& arg)
    : ksys::act::ai::Action(arg), mWarpMtx(sead::Matrix34f::ident), mScale(sead::Vector3f::ones) {}

WarpToAnchor::~WarpToAnchor() = default;

bool WarpToAnchor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WarpToAnchor::loadParams_() {
    getDynamicParam(&mDirectionY_d, "DirectionY");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDestinationX_d, "DestinationX");
}

bool WarpToAnchor::oneShot_() {
    if (!mActor)
        return false;

    // A raw copy reproduces the original's bulk copy of the three components.
    memcpy(&mScale, &mActor->getScale(), sizeof(mScale));
    calcWarpMatrix();
    mActor->setMtx(mWarpMtx, false, true);

    if (auto* npc = sead::DynamicCast<act::NPC>(mActor)) {
        npc->mWarpDestY = mWarpMtx.getTranslation().y;
        npc->mFlags |= 2;
    }
    return true;
}

void WarpToAnchor::calcWarpMatrix() {
    const sead::Vector3f pos(*mDestinationX_d, *mDestinationY_d, *mDestinationZ_d);
    mWarpMtx.makeSRT(mScale, sead::Vector3f(0.0f, sead::Mathf::deg2rad(*mDirectionY_d), 0.0f), pos);
}

}  // namespace uking::action
