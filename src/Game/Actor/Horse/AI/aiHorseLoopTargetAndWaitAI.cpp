#include "Game/Actor/Horse/AI/aiHorseLoopTargetAndWaitAI.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/actRideable.h"
#include "Game/Actor/actWildHorseMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

HorseLoopTargetAndWaitAI::HorseLoopTargetAndWaitAI(const InitArg& arg) : HorseLoopTarget(arg) {}

// NON_MATCHING: pure codegen difference. clang calls the base HorseLoopTarget destructor, which
// was emitted as a separate function, instead of inlining it as the original does.
HorseLoopTargetAndWaitAI::~HorseLoopTargetAndWaitAI() = default;

bool HorseLoopTargetAndWaitAI::init_(sead::Heap* heap) {
    return HorseLoopTarget::init_(heap);
}

// NON_MATCHING: pure codegen difference. The operands of the slot flag update are commuted
// relative to the original.
void HorseLoopTargetAndWaitAI::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseLoopTarget::enter_(params);

    mSlotFlags.makeAllZero();
    if (auto* mgr = uking::act::WildHorseMgr::instance()) {
        if (!mgr->tryAcquireHorseLoopTarget()) {
            changeChild("待機");
            return;
        }
        const volatile s32 bit = 0;
        mSlotFlags.setBit(bit);
    }

    changeToMoveToNextRailPoint(true);
}

// NON_MATCHING: pure codegen difference. The operands of the slot flag test are commuted relative
// to the original.
void HorseLoopTargetAndWaitAI::leave_() {
    const volatile s32 bit = 0;
    if (mSlotFlags.isOnBit(bit)) {
        if (auto* mgr = uking::act::WildHorseMgr::instance())
            mgr->releaseHorseLoopTarget();
    }
}

inline void HorseLoopTargetAndWaitAI::updateWaitTime() {
    const f32 min = *mMinWaitTime_s;
    const f32 max = *mMaxWaitTime_s;
    mWaitTime = sead::GlobalRandom::instance()->getF32Range(min, max);
}

// NON_MATCHING: pure codegen difference. The temporary bit index and the floating-point
// temporaries are spilled at different frame offsets, and the operands of the slot flag
// update/test are commuted relative to the original.
void HorseLoopTargetAndWaitAI::calc_() {
    auto* child = getCurrentChild();
    const char* name = child->getName();
    auto* mgr = uking::act::WildHorseMgr::instance();

    if (sead::SafeString(name) == "待機") {
        ksys::Timer::update(&mWaitTime, -1.0f);
        if (!(child->isFinished() || child->isFailed() ||
              (child->isChangeable() && mWaitTime < 0.0f)))
            return;

        if (mgr) {
            const volatile s32 bit = 0;
            if (!mSlotFlags.isOnBit(bit)) {
                if (!mgr->tryAcquireHorseLoopTarget()) {
                    if (child->isFinished() || child->isFailed()) {
                        changeChild("待機");
                        return;
                    }
                    updateWaitTime();
                    return;
                }
                mSlotFlags.setBit(bit);
            }
        }

        changeToMoveToNextRailPoint(false);
        return;
    }

    if (!child->isFinished() && !child->isFailed())
        return;

    if (!(sead::GlobalRandom::instance()->getF32() < *mChangeWaitRate_s)) {
        changeToMoveToNextRailPoint(false);
        return;
    }

    if (mgr) {
        const volatile s32 bit = 0;
        mSlotFlags.resetBit(bit);
        mgr->releaseHorseLoopTarget();
    }
    changeChild("待機");
    updateWaitTime();
}

// NON_MATCHING: pure codegen difference. The zero gear argument is passed as a 32-bit value,
// while the original widens it to 64 bits.
void HorseLoopTargetAndWaitAI::changeToMoveToNextRailPoint(bool reset) {
    ksys::act::ai::InlineParamPack params;

    advanceRailPointIndex(this);

    if (reset) {
        if (auto* rideable = mActor->getRideable())
            setAnimalGear(rideable, 0, 0);
        if (auto* nav_mesh = mActor->getNavMeshCharacter())
            nav_mesh->resetSearchResult();
    }

    params.addVec3(getCurrentRailPointPos(), "TargetPos", -1);
    changeChild("指定位置に移動", &params);
}

ksys::map::Rail* HorseLoopTargetAndWaitAI::getRail() {
    if (auto* horse = sead::DynamicCast<uking::act::HorseBase>(mActor))
        return horse->mRail;
    return HorseLoopTarget::getRail();
}

bool HorseLoopTargetAndWaitAI::handleMessage_(const ksys::Message& message) {
    return false;
}

void HorseLoopTargetAndWaitAI::loadParams_() {
    HorseLoopTarget::loadParams_();
    getStaticParam(&mChangeWaitRate_s, "ChangeWaitRate");
    getStaticParam(&mMaxWaitTime_s, "MaxWaitTime");
    getStaticParam(&mMinWaitTime_s, "MinWaitTime");
}

}  // namespace uking::ai
