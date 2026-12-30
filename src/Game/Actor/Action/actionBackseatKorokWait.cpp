#include "Game/Actor/Action/actionBackseatKorokWait.h"

#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

BackseatKorokWait::BackseatKorokWait(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BackseatKorokWait::~BackseatKorokWait() = default;

bool BackseatKorokWait::init_(sead::Heap* heap) {
    if (auto* npc = sead::DynamicCast<uking::act::NPC>(mActor))
        npc->mWeaponEquipState = 0;
    return true;
}

void BackseatKorokWait::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mActor->isCalc()) {
        const auto pos = mActor->getMtx().getTranslation();
        const auto player = uking::act::getPlayerPosition();
        const f32 distance = (pos - player).length();
        if (distance < *mDisappearDist_s) {
            mShouldDisappear = true;
            mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
        } else {
            mShouldDisappear = false;
        }
        if (auto* npc = sead::DynamicCast<uking::act::NPC>(mActor))
            npc->mWeaponEquipState = 0;
    }
    playAS(mWaitASName_s.cstr(), false, 0, 0, -1.0f);
}

void BackseatKorokWait::leave_() {
    ksys::act::ai::Action::leave_();
}

void BackseatKorokWait::loadParams_() {
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mDisappearDist_s, "DisappearDist");
    getStaticParam(&mWaitASName_s, "WaitASName");
    getStaticParam(&mAppearASName_s, "AppearASName");
    getStaticParam(&mDisappearASName_s, "DisappearASName");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
}

// NON_MATCHING: The last matrix row load and translation temporaries are scheduled differently.
void BackseatKorokWait::calc_() {
    const auto pos = mActor->getMtx().getTranslation();
    const auto player = uking::act::getPlayerPosition();
    const bool was_latched = mShouldDisappear;
    const f32 distance = (pos - player).length();
    if (!was_latched) {
        if (distance < *mDisappearDist_s) {
            mShouldDisappear = true;
            playAS(mDisappearASName_s.cstr(), false, 0, 0, -1.0f);
        }
    } else if (distance > *mAppearDist_s) {
        mShouldDisappear = false;
        if (mActor->getASList()->getCurrentASName(0, 0) == mWaitASName_s)
            playAS(mAppearASName_s.cstr(), false, 0, 0, -1.0f);
    }

    const bool should_disappear = mShouldDisappear;
    const bool is_disappearing = mActor->getASList()->getCurrentASName(0, 0) == mDisappearASName_s;
    if (should_disappear) {
        // Still poll Disappear, but don't start another animation while latched.
        if (is_disappearing)
            mActor->getASList()->isASFinished(0, 0);
    } else if (is_disappearing && mActor->getASList()->isASFinished(0, 0)) {
        playAS(mAppearASName_s.cstr(), false, 0, 0, -1.0f);
    } else if (mActor->getASList()->getCurrentASName(0, 0) == mAppearASName_s &&
               mActor->getASList()->isASFinished(0, 0)) {
        playAS(mWaitASName_s.cstr(), false, 0, 0, -1.0f);
    }

    auto dir = player - pos;
    dir.y = 0.0f;
    auto forward = mActor->getMtx().getBase(2);
    forward.y = 0.0f;
    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, forward, dir, sead::Vector3f::ey);
    f32 turn = 0.0f;
    ksys::VFR::lerp(&turn, angle, 0.1f);
    sead::Vector3f rotation(0.0f, axis.y * turn, 0.0f);
    rotation *= ksys::VFR::instance()->getDeltaFrame();
    sead::Matrix34f rot;
    rot.makeR(rotation);
    sead::Matrix34f result = mActor->getMtx();
    result *= rot;
    mActor->setMtx(result, false, true);
}

}  // namespace uking::action
