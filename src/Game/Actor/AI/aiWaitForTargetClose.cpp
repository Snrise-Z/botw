#include "Game/Actor/AI/aiWaitForTargetClose.h"

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

WaitForTargetClose::WaitForTargetClose(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WaitForTargetClose::~WaitForTargetClose() = default;

bool WaitForTargetClose::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WaitForTargetClose::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToApproachOrWaitChild();
}

void WaitForTargetClose::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WaitForTargetClose::changeToApproachOrWaitChild() {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    const f32 distance = (actor_pos - *mTargetPos_d).length();

    if (shouldFinishWait(distance)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("近づき反応", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("待機", &pack);
    }
}

void WaitForTargetClose::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        setFinished();
    } else if (child->isChangeable()) {
        if (isCurrentChild("待機")) {
            const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
            const f32 distance = (actor_pos - *mTargetPos_d).length();

            if (shouldFinishWait(distance)) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("近づき反応", &pack);
            } else if (uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s) + *mFailRange_s <
                       distance) {
                setFailed();
            }
        }
    }

    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

bool WaitForTargetClose::shouldFinishWait(f32 distance) {
    return uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s) + *mRange_s >= distance;
}

void WaitForTargetClose::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mFailRange_s, "FailRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
