#include "Game/Actor/AI/aiGuardianMiniTargetOnScalffold.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "math/seadMathCalcCommon.h"

namespace uking::ai {

GuardianMiniTargetOnScalffold::GuardianMiniTargetOnScalffold(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

GuardianMiniTargetOnScalffold::~GuardianMiniTargetOnScalffold() = default;

void GuardianMiniTargetOnScalffold::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToActionOrRangedAction(true);
}

void GuardianMiniTargetOnScalffold::changeToActionOrRangedAction(bool isEntering) {
    const sead::Vector3f target_pos = *mTargetPos_d;
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const f32 dx = target_pos.x - actor_pos.x;
    const f32 dz = target_pos.z - actor_pos.z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    if (isEntering) {
        if (dist >= *mFarDist_s)
            changeToRangedAction();
        else
            changeToAction();
    } else {
        if (isCurrentChild("行動")) {
            if (dist >= *mFarDist_s)
                changeToRangedAction();
        } else if (isCurrentChild("遠距離行動")) {
            if (dist <= *mNearDist_s)
                changeToAction();
        }
    }
}

inline void GuardianMiniTargetOnScalffold::changeToAction() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("行動", &params);
}

inline void GuardianMiniTargetOnScalffold::changeToRangedAction() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("遠距離行動", &params);
}

void GuardianMiniTargetOnScalffold::calc_() {
    setBoneControlLookAtPosWithOffset(mActor, *mTargetPos_d);
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");

    if (getCurrentChild()->isFinished())
        setFinished();
    else if (getCurrentChild()->isFailed())
        setFailed();
    else if (getCurrentChild()->isChangeable())
        changeToActionOrRangedAction(false);
}

void GuardianMiniTargetOnScalffold::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GuardianMiniTargetOnScalffold::loadParams_() {
    auto* far_dist = &mFarDist_s;
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(far_dist, "FarDist");
    getStaticParam(&mNearDist_s, "NearDist");
}

}  // namespace uking::ai
