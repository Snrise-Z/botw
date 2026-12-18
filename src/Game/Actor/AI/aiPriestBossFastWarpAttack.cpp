#include "Game/Actor/AI/aiPriestBossFastWarpAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::ai {

PriestBossFastWarpAttack::PriestBossFastWarpAttack(const InitArg& arg)
    : SiteBossSwordApproachRoot(arg) {}

PriestBossFastWarpAttack::~PriestBossFastWarpAttack() = default;

bool PriestBossFastWarpAttack::init_(sead::Heap* heap) {
    return SiteBossSwordApproachRoot::init_(heap);
}

void PriestBossFastWarpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsAfterImagePosSaved = false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (getEnemyTargetLink(mActor) &&
        ksys::act::acquireActor(getEnemyTargetLink(mActor), &accessor)) {
        if (!uking::act::isBgGroundHitFromAccess(accessor))
            uking::act::setPriestBossFreeMoving(*mIsCloseMove_s, mActor);
    }

    SiteBossSwordApproachRoot::enter_(params);
}

void PriestBossFastWarpAttack::leave_() {
    SiteBossSwordApproachRoot::leave_();

    if (!isFinished())
        uking::act::setPriestBossFreeMoving(false, mActor);
}

void PriestBossFastWarpAttack::loadParams_() {
    SiteBossSwordApproachRoot::loadParams_();
}

void PriestBossFastWarpAttack::calc_() {
    SiteBossSwordApproachRoot::calc_();
}

// NON_MATCHING: the compiler copies the four recorded after image positions as a single block
// copy instead of one position at a time. Every value stored is identical.
bool PriestBossFastWarpAttack::updateMoveDstPos() {
    const bool result = SiteBossSwordApproachRoot::updateMoveDstPos();

    if (*mIsCloseMove_s)
        mAfterImagePos[2].y -= 0.5f;

    sead::Vector3f target_pos = *getEnemyTargetPos(mActor);

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.setStartAndDisplacementScaled(target_pos + sead::Vector3f(0.0f, 1.0f, 0.0f),
                                        sead::Vector3f::ey, -75.0f);

    sead::Vector3f hit_pos = target_pos;
    f32 target_y = target_pos.y;
    bool snap_to_ground = false;
    if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        query.getHitPosition(&hit_pos);
        if (sead::Mathf::abs(target_pos.y - hit_pos.y) <= 1.0f)
            snap_to_ground = true;
        else
            target_y = hit_pos.y;
    }

    if (snap_to_ground) {
        for (s32 i = 0; i < 4; ++i)
            mAfterImagePos[i].y = hit_pos.y;
    } else if (!*mIsCloseMove_s) {
        for (s32 i = 0; i < 4; ++i)
            mAfterImagePos[i].y += (target_y - mAfterImagePos[i].y) * i;
    }

    if (!mIsAfterImagePosSaved) {
        mIsAfterImagePosSaved = true;
        for (s32 i = 0; i < 4; ++i)
            mSavedAfterImagePos[i] = mAfterImagePos[i];
    }

    return result;
}

void PriestBossFastWarpAttack::changeToMoveStart() {
    uking::act::addTgtRigidBodiesToWorld(mActor);
    updateMoveDstPos();

    ksys::act::ai::InlineParamPack params;
    params.addVec3(mAfterImagePos[0], "TargetPos", -1);
    changeChild("移動開始", &params);
}

void PriestBossFastWarpAttack::changeToSlowMove() {
    uking::act::addTgtRigidBodiesToWorld(mActor);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(mSavedAfterImagePos[0], "AfterImage0Pos", -1);
    params.addVec3(mSavedAfterImagePos[1], "AfterImage1Pos", -1);
    params.addVec3(mSavedAfterImagePos[2], "MoveDstPos", -1);
    params.addFloat(mCurrentFrame, "CurrentFrame", -1);
    changeChild("スロー時移動", &params);
}

bool PriestBossFastWarpAttack::shouldStartMove() {
    return true;
}

}  // namespace uking::ai
