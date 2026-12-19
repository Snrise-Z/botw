#include "Game/Actor/AI/aiAddSwarmMove.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

AddSwarmMove::AddSwarmMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AddSwarmMove::~AddSwarmMove() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

bool AddSwarmMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AddSwarmMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mEndBySensor = false;

    auto* swarm = sead::DynamicCast<uking::act::Swarm>(mActor);
    if (!swarm || *mSubAccRateMin_s > *mSubAccRateMax_s) {
        setFailed();
        return;
    }

    mMoveVec = sead::Vector3f::zero;
    mMoveTimerMin = 5;
    mMoveTimerMax = 5;
    mMoveTimer = 5.0f;

    for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
        if (auto* unit = swarm->mUnits[i]) {
            unit->mSubAccRate =
                sead::GlobalRandom::instance()->getF32Range(*mSubAccRateMin_s, *mSubAccRateMax_s);
        }
    }

    mSensorTimer.reset(0.0f, 1.0f);
    swarm->setMaterialAnim(mAnimName_s);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("移動", &pack);
}

void AddSwarmMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AddSwarmMove::loadParams_() {
    getStaticParam(&mIgnoreSensorTime_s, "IgnoreSensorTime");
    getStaticParam(&mSubSpeed_s, "SubSpeed");
    getStaticParam(&mSubAccRateMin_s, "SubAccRateMin");
    getStaticParam(&mSubAccRateMax_s, "SubAccRateMax");
    getStaticParam(&mIsEndBySensor_s, "IsEndBySensor");
    getStaticParam(&mAnimName_s, "AnimName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void AddSwarmMove::calc_() {
    auto* actor = mActor;
    sead::Vector3f move_vec;
    s32 num_collisions = 0;
    const bool is_valid = uking::act::updateSwarmMembersMoveDefaultMaybe(
        actor, &move_vec, &mMoveVec, &num_collisions, false, *mSubSpeed_s);

    f32& timer = mMoveTimer;
    if (num_collisions != 0) {
        s32 duration = mMoveTimerMin;
        if (mMoveTimerMin != mMoveTimerMax)
            duration = sead::GlobalRandom::instance()->getS32Range(mMoveTimerMin, mMoveTimerMax);
        timer = static_cast<f32>(duration);
    } else {
        ksys::Timer::update(&timer, -1.0f);
    }

    if (timer <= 0.0f)
        mMoveVec = sead::Vector3f::zero;
    else
        mMoveVec = move_vec;

    if (*mIsEndBySensor_s && mSensorTimer.value >= static_cast<f32>(*mIgnoreSensorTime_s)) {
        if (!is_valid)
            mEndBySensor = true;
    } else {
        mSensorTimer.update();
    }
}

bool AddSwarmMove::isFailed() const {
    if (mEndBySensor || mFlags.isOn(Flag::Failed))
        return true;

    return getCurrentChild()->isFailed();
}

bool AddSwarmMove::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
