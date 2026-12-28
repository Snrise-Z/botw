#include "Game/Actor/AI/aiLynelAttackThroughMove.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// NON_MATCHING: The timer bounds are cleared earlier, before the parameter pointers.
LynelAttackThroughMove::LynelAttackThroughMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelAttackThroughMove::~LynelAttackThroughMove() = default;

bool LynelAttackThroughMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelAttackThroughMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void LynelAttackThroughMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelAttackThroughMove::loadParams_() {
    getStaticParam(&mSideOffsetDirType_s, "SideOffsetDirType");
    getStaticParam(&mCliffFailTime_s, "CliffFailTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSideOffset_s, "SideOffset");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getStaticParam(&mAcceptableRadius_s, "AcceptableRadius");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void LynelAttackThroughMove::changeToDrawNearChild() {
    u32 time = u32(mCliffFailTimeMin);
    if (mCliffFailTimeMin != mCliffFailTimeMax)
        time += sead::GlobalRandom::instance()->getU32(u32(mCliffFailTimeMax) - time);
    mCliffFailTimer = static_cast<f32>(s32(time));

    const auto& target = *mTargetPos_d;
    const int side = *mSideOffsetDirType_s;
    sead::Vector3f pos;
    if (side != 0) {
        sead::Vector3f dir;
        mActor->getMtx().getBase(dir, 0);
        dir.normalize();
        if (side == 2)
            dir = -dir;
        pos.setScaleAdd(*mSideOffset_s, dir, target);
    } else {
        pos = target;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("近づき", &pack);
}

bool LynelAttackThroughMove::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (isCurrentChild("通り過ぎ"))
        return getCurrentChild()->isFinished();
    return false;
}

void LynelAttackThroughMove::calcThroughMoveDestPos(sead::Vector3f* out) {
    const auto& target = *mTargetPos_d;
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f dir;
    if (*mSideOffsetDirType_s == 0 ||
        sead::Vector2f(pos.x - target.x, pos.z - target.z).length() <= *mSideOffset_s) {
        mActor->getMtx().getBase(dir, 2);
        dir.normalize();
    } else {
        dir = target - pos;
        dir.normalize();
    }

    sead::Vector3f dest;
    dest.setScaleAdd(*mThroughDist_s, dir, target);
    sead::Vector3f reached;
    if (act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &dest, &reached, -1))
        *out = dest;
    else
        *out = reached;
}

}  // namespace uking::ai
