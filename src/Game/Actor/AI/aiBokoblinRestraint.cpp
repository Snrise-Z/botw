#include "Game/Actor/AI/aiBokoblinRestraint.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The instruction scheduler places the address computation
// for the handle member and the vtable pointer adjustment in a different order; the values and
// result are identical.
BokoblinRestraint::BokoblinRestraint(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BokoblinRestraint::~BokoblinRestraint() = default;

void BokoblinRestraint::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsNonStalBokoblinOrPart1Present = uking::act::isNonStalBokoblinOrPart1Present(getActor());
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);

    createRockWeaponAndIntimidate(this);
    mTimer.reset(static_cast<f32>(*mLostTimer_s));
}

void BokoblinRestraint::leave_() {
    mProcHandle.deleteProc();
    getActor()->resetConnectedCalcChild(false);
    clearBoneControlLookAt(getActor());
}

bool BokoblinRestraint::isChangeable() const {
    if (getCurrentChild()->isChangeable())
        return true;

    auto* child = getCurrentChild();
    if (child->isFinished())
        return true;
    return child->isFailed();
}

// NON_MATCHING: pure codegen difference. The temporary copy of the target position is kept in a
// different stack slot, which shifts the stack offsets of the other locals and makes the compiler
// address them through the frame pointer instead of the stack pointer; the logic and values are
// identical.
void BokoblinRestraint::calc_() {
    sead::Vector3f target_pos(*mTargetPos_d);
    setBoneControlLookAtPosWithOffset(getActor(), target_pos);

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("投石")) {
            if (!getActor()->getConnectedCalcChild() && !mProcHandle.isAllocatedOrFailed()) {
                ksys::act::InstParamPack pack;
                pack->addPosition(getActor()->getMtx().getTranslation());
                ksys::act::ActorCreator::addScale(
                    pack, sead::GlobalRandom::instance()->getF32() * 0.4f + 0.8f);
                ksys::act::ActorCreator::instance()->requestCreateActor(
                    "Rock_Weapon", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
                    &mProcHandle, &pack, nullptr, 1);
            }
            createRockWeaponAndIntimidate(this);
        } else if (!updateRockWeaponCreation(this)) {
            createRockWeaponAndIntimidate(this);
        }
    }

    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");

    if (getCurrentChild()->isChangeable() && updateTargetInConeTimer())
        setFailed();
}

bool BokoblinRestraint::updateTargetInConeTimer() {
    sead::Vector3f pos;
    sead::Vector3f forward;
    if (auto* awareness = getActor()->getAwareness()) {
        forward.x = awareness->mBodyMtx(0, 2);
        forward.y = awareness->mBodyMtx(1, 2);
        forward.z = awareness->mBodyMtx(2, 2);
        pos = awareness->mSightPosition;
    } else {
        const sead::Matrix34f& mtx = getActor()->getMtx();
        mtx.getTranslation(pos);
        forward.x = mtx(0, 2);
        forward.y = mtx(1, 2);
        forward.z = mtx(2, 2);
    }

    if (uking::act::isPosInConeAndUnobstructed(*getEnemyTargetAttentionPos(getActor()), pos,
                                               forward, *mLostRange_s, *mLostVMin_s, *mLostVMax_s,
                                               sead::Mathf::pi(), sead::Mathf::maxNumber(), 0.0f)) {
        mTimer.reset(static_cast<f32>(*mLostTimer_s));
    } else {
        mTimer.update();
    }

    return mTimer.value <= sead::Mathf::epsilon();
}

void BokoblinRestraint::changeToThrowStone() {
    getActor()->setConnectedCalcChild(mProcHandle.releaseAndWakeProc(), false);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("投石", &params);
}

void BokoblinRestraint::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mLostRange_s, "LostRange");
}

}  // namespace uking::ai
