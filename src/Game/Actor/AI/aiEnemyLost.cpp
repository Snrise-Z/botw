#include "Game/Actor/AI/aiEnemyLost.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

EnemyLost::EnemyLost(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyLost::~EnemyLost() = default;

bool EnemyLost::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool EnemyLost::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool EnemyLost::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool EnemyLost::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyLost::enter_(ksys::act::ai::InlineParamPack* params) {
    auto& flags = getActor()->getActorFlags2();
    flags.reset(ksys::act::Actor::ActorFlag2::IsAlert);
    flags.reset(ksys::act::Actor::ActorFlag2::IsAware);
    changeToLostAction();
}

// NON_MATCHING: the compiler computes the address of the inline parameter pack used by its
// destructor one instruction earlier, before changeChild instead of after it (pure instruction
// scheduling difference).
void EnemyLost::changeToLostAction() {
    ksys::act::ai::InlineParamPack pack;

    if (hasPlacementRails(getActor())) {
        sead::Vector3f rail_pos;
        if (!getActor()->getMapObject() || !getActor()->getMapObject()->getRails_0() ||
            uking::act::findNearestRailPointMaybe(&rail_pos, getActor())) {
            setFinished();
        }
        pack.addVec3(rail_pos, "TargetPos", -1);
        mRailCheckTimer = static_cast<f32>(*mRailCheckInterval_s);
    } else {
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    }

    const char* name;
    if (!*mSealForceReturn_s && isEnemyForceWarpReturnLOD(getActor()))
        name = "強制帰還";
    else
        name = "行動";
    changeChild(name, &pack);
}

void EnemyLost::calc_() {
    if (!*mSealForceReturn_s && !isCurrentChild("強制帰還") &&
        isEnemyForceWarpReturnLOD(getActor())) {
        sead::Vector3f target_pos;
        if (hasPlacementRails(getActor())) {
            if (!getActor()->getMapObject() || !getActor()->getMapObject()->getRails_0() ||
                uking::act::findNearestRailPointMaybe(&target_pos, getActor())) {
                setFinished();
                return;
            }
        } else {
            target_pos = *mTargetPos_d;
        }

        if (!visibilityCheckMaybe(target_pos, *mForceReturnNoCameraRad_s)) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("強制帰還", &pack);
        }
    }

    if (hasPlacementRails(getActor())) {
        ksys::Timer::update(&mRailCheckTimer, -1.0f);
        if (mRailCheckTimer <= 0.0f) {
            sead::Vector3f target_pos;
            if (!getActor()->getMapObject() || !getActor()->getMapObject()->getRails_0() ||
                uking::act::findNearestRailPointMaybe(&target_pos, getActor())) {
                setFinished();
            }
            getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
            mRailCheckTimer = static_cast<f32>(*mRailCheckInterval_s);
        }
    }
}

void EnemyLost::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: the compiler keeps the address of the rail check interval parameter in an extra
// callee-saved register and uses a larger stack frame (pure register allocation difference).
void EnemyLost::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mRailCheckInterval_s, "RailCheckInterval");
    getStaticParam(&mSealForceReturn_s, "SealForceReturn");
    getStaticParam(&mForceReturnNoCameraRad_s, "ForceReturnNoCameraRad");
}

}  // namespace uking::ai
