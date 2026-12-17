#include "Game/Actor/AI/aiRemainsElectricBGCamera.h"

#include <prim/seadDelegate.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

RemainsElectricBGCamera::RemainsElectricBGCamera(const InitArg& arg)
    : RailMoveRemainsBGCamera(arg) {}

RemainsElectricBGCamera::~RemainsElectricBGCamera() {
    mLeg1LKey.remove();
    mLeg1RKey.remove();
    mLeg2LKey.remove();
    mLeg2RKey.remove();
}

bool RemainsElectricBGCamera::init_(sead::Heap* heap) {
    return RailMoveRemainsBGCamera::init_(heap);
}

void RemainsElectricBGCamera::enter_(ksys::act::ai::InlineParamPack* params) {
    mParentActorLink.reset();
    mLeg1LKey.remove();
    mLeg1RKey.remove();
    mLeg2LKey.remove();
    mLeg2RKey.remove();
    mSearchRetryCount = 0;
    RailMoveRemainsBGCamera::enter_(params);
}

void RemainsElectricBGCamera::leave_() {
    RailMoveRemainsBGCamera::leave_();
}

void RemainsElectricBGCamera::loadParams_() {
    RailMoveRemainsBGCamera::loadParams_();
    getStaticParam(&mParentActorName_s, "ParentActorName");
}

f32 RemainsElectricBGCamera::getMoveSpeed() {
    if (!mParentActorLink.hasProc())
        return 0.0f;

    auto* parent = static_cast<ksys::act::Actor*>(mActor->getConnectedCalcParent());
    if (!sead::IsDerivedFrom<ksys::act::BaseProc>(parent))
        return 0.0f;

    auto* as_list = parent->getASList();
    if (!as_list || as_list->mBoneIndex == -1 || as_list->mBoneIndex2 == -1)
        return 0.0f;

    return as_list->getAnimDrivenMoveVec().z;
}

}  // namespace uking::ai
