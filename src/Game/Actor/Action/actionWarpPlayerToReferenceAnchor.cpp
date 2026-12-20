#include "Game/Actor/Action/actionWarpPlayerToReferenceAnchor.h"

#include <cstring>
#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Scene/Resetter.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace uking::action {

WarpPlayerToReferenceAnchor::WarpPlayerToReferenceAnchor(const InitArg& arg)
    : ksys::act::ai::Action(arg), mScale(sead::Vector3f::zero) {}

WarpPlayerToReferenceAnchor::~WarpPlayerToReferenceAnchor() = default;

bool WarpPlayerToReferenceAnchor::init_(sead::Heap* heap) {
    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);

    if (accessor.hasProc()) {
        // A raw copy reproduces the original's bulk copy of the three components.
        memcpy(&mScale, &act::getActorScale(&accessor), sizeof(mScale));
    } else {
        mScale = sead::Vector3f(1, 1, 1);
    }

    return true;
}

// NON_MATCHING: only register allocation and instruction scheduling differ (the object and
// resetter pointers live in different registers and the destination and rotation vectors are read
// in a different order). The same calls happen in the same order with the same values. Codegen
// only.
void WarpPlayerToReferenceAnchor::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* resetter = Resetter::instance();
    if (!resetter || !mActor)
        return setFailed();

    ksys::map::Object* obj =
        ksys::act::findLinkReferenceObj(mActor, "DestinationAnchor", "", nullptr);
    if (!obj)
        return setFailed();

    const sead::Vector3f rotate(0.0f, sead::Mathf::rad2deg(obj->getRotate().y), 0.0f);
    const sead::Vector3f translate = obj->getTranslate();
    if (!resetter->requestWarpResetToPos(0, 1, translate, rotate, mScale, "", false))
        return setFailed();

    auto* placement_mgr = ksys::map::PlacementMgr::instance();
    placement_mgr->mWarpPlayerPosFrames = 1;
    placement_mgr->mWarpPlayerPos = translate;
}

void WarpPlayerToReferenceAnchor::leave_() {
    ksys::act::ai::Action::leave_();
}

void WarpPlayerToReferenceAnchor::loadParams_() {}

void WarpPlayerToReferenceAnchor::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* resetter = Resetter::instance();
    if (!resetter)
        return setFailed();

    if (resetter->finishedReset())
        setFinished();
}

}  // namespace uking::action
