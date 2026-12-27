#include "Game/Actor/Action/actionSwarmFlyAttack.h"

#include <algorithm>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

SwarmFlyAttack::SwarmFlyAttack(const InitArg& arg) : SwarmFlyMove(arg) {}

SwarmFlyAttack::~SwarmFlyAttack() = default;

bool SwarmFlyAttack::init_(sead::Heap* heap) {
    return SwarmFlyMove::init_(heap);
}

void SwarmFlyAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    // Apply the attack animation to approaching units individually, not the whole swarm.
    mIsSetMaterialAnim = false;
    SwarmFlyMove::enter_(params);
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm) {
        setFailed();
        return;
    }

    act::addAllAttackRigidBodiesToWorld(swarm);
    auto* sensor = act::getActorAttackSensor(swarm);
    const auto* attack = swarm->getParam()->getRes().mGParamList->getAttack();
    sensor->setAttackParams(0.0f, 0x2000, 0x4001, attack->mPower.ref(), attack->mImpulse.ref(), 0,
                            1, -1, false, 1, -1);
    mCloseRangeTimer.reset(0.0f, 1.0f);
    mWasInRange = false;
    updateUnitMaterialAnim();
}

void SwarmFlyAttack::updateUnitMaterialAnim() {
    if (mMaterialAnimName_s.isEmpty())
        return;

    auto* swarm = static_cast<act::Swarm*>(mActor);
    const auto pos = swarm->getMtx().getTranslation();
    sead::Vector3f target;
    getTargetPosWithHeightOffset(&target);
    if ((pos - target).length() >= *mApplyMaterialAnimDist_s)
        return;

    const s32 num_units = swarm->mUnits.size();
    s32 remaining =
        std::max(1, s32(*mApplyMaterialAnimNumPerFrame_s * ksys::VFR::instance()->getDeltaFrame()));
    for (s32 i = 0; i < num_units; ++i) {
        auto* unit = swarm->mUnits[i];
        if (!unit)
            continue;
        if ((unit->mLocalMtx.getTranslation() - target).length() <= *mApplyMaterialAnimDist_s &&
            unit->setMaterialAnim(*mMaterialAnimFrame_s, mMaterialAnimName_s)) {
            if (--remaining <= 0)
                break;
        }
    }
}

void SwarmFlyAttack::calc_() {
    if (isFinished() || isFailed())
        return;

    updateUnitMaterialAnim();
    const bool in_range = isWithinTargetRange();
    if (!in_range && mWasInRange) {
        setFinished();
        return;
    }
    mWasInRange = in_range;
    if (in_range) {
        mCloseRangeTimer.update();
        mFlags.reset(Flag::Changeable);
    } else {
        mCloseRangeTimer.reset(0.0f, 1.0f);
    }

    if (mCloseRangeTimer.value > *mFailTimeInClosePos_s) {
        setFailed();
        return;
    }
    if (!in_range && !moveTowardsTarget())
        setFailed();
    if (!updateMoveTarget())
        setFailed();
}

void SwarmFlyAttack::leave_() {
    if (auto* swarm = sead::DynamicCast<act::Swarm>(mActor))
        act::removeAllAttackRigidBodiesFromWorld(swarm);
    SwarmFlyMove::leave_();
}

void SwarmFlyAttack::loadParams_() {
    SwarmFlyMove::loadParams_();
    getStaticParam(&mFailTimeInClosePos_s, "FailTimeInClosePos");
    getStaticParam(&mApplyMaterialAnimNumPerFrame_s, "ApplyMaterialAnimNumPerFrame");
    getStaticParam(&mApplyMaterialAnimDist_s, "ApplyMaterialAnimDist");
}

}  // namespace uking::action
