#include "Game/Actor/AI/aiEnemyWarnNoticeSelect.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/AOC/aocHardModeManager.h"
#include "Game/Actor/AI/aiIsSameActorLinkAsFilterTargetFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensorParam.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

namespace {

/// Returns a random value in [min, max), or min if the range is empty.
s32 randomNoticeTime(s32 min, s32 max) {
    if (min != max)
        min += sead::GlobalRandom::instance()->getU32(max - min);
    return min;
}

/// Applies the Master Mode enemy notice duration reduction to `value` if it is enabled.
void modifyEnemyNoticeDurationForHardMode(f32* value) {
    const auto* hard_mode = aoc::HardModeManager::instance();
    if (!hard_mode)
        return;
    if (!hard_mode->checkFlag(aoc::HardModeManager::Flag::EnableHardMode))
        return;
    if (!hard_mode->isHardModeChangeOn(
            aoc::HardModeManager::HardModeChange::EnableShorterEnemyNotice))
        return;
    hard_mode->modifyEnemyNoticeDuration(value);
}

/// Reads the notice state returned by `Actor::m94`. Actor.h (owned by another task) currently
/// declares the virtual as returning void, so the call is made through a correctly typed pointer.
s32 getActorNoticeState(ksys::act::Actor* actor) {
    using M94 = s32 (ksys::act::Actor::*)();
    return (actor->*reinterpret_cast<M94>(&ksys::act::Actor::m94))();
}

}  // namespace

// NON_MATCHING: the compiler merges the zero initializations of the tail members (0x128 onwards)
// into one wider store instead of separate stores (pure store merging difference).
EnemyWarnNoticeSelect::EnemyWarnNoticeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the inlined MessageReceiverEnemyNotice destructor recomputes the target link's
// address for the second reset instead of keeping it in a callee-saved register (pure register
// allocation difference).
EnemyWarnNoticeSelect::~EnemyWarnNoticeSelect() = default;

bool EnemyWarnNoticeSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool EnemyWarnNoticeSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool EnemyWarnNoticeSelect::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool EnemyWarnNoticeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyWarnNoticeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    mCounter = 0;
    mIsWarned = false;
    mWasNoticeShown = true;

    f32 notice_time =
        static_cast<f32>(*mWarnNoticeTime_s) +
        static_cast<f32>(*mWarnNoticeTimeRnd_s) * sead::GlobalRandom::instance()->getF32();
    modifyEnemyNoticeDurationForHardMode(&notice_time);
    mWarnTimer = notice_time;

    const s32 lost_counter = *mLostCounter_s;
    mLostTimerMax = lost_counter + sead::GlobalRandom::instance()->getU32(10);
    mLostTimerMin = sead::Mathi::min(lost_counter, mLostTimerMax);
    mBlinkTimerMin = 3;
    mBlinkTimerMax = 3;

    ksys::act::Actor* actor = getActor();
    if (*mIsTrgChangeUnderWaterState_a ||
        actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000)) {
        changeToDiscover(false);
    } else if (*mForceNotice_d || getTargetNoticeLevel() == 2) {
        changeToDiscover(true);
    } else {
        if (isPlayerProfile(mTargetActor_d))
            actor->m93(2, 0.0f);
        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_1000000);
        changeToAlertChild();
    }
}

// NON_MATCHING: the compiler keeps the notice level and the address of the lost timer in different
// registers (pure register allocation difference).
void EnemyWarnNoticeSelect::calc_() {
    const s32 notice_level = getTargetNoticeLevel();

    if (notice_level == 0) {
        ksys::Timer::update(&mLostTimer, -1.0f);
        ksys::Timer::update(&mBlinkTimer, -1.0f);
    } else {
        mLostTimer = static_cast<f32>(randomNoticeTime(mLostTimerMin, mLostTimerMax));
        mBlinkTimer = static_cast<f32>(randomNoticeTime(mBlinkTimerMin, mBlinkTimerMax));
    }

    isPlayerProfile(mTargetActor_d);

    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("警戒")) {
            finishWarn();
        } else if (child->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    } else if (child->isChangeable() && isCurrentChild("警戒")) {
        if (shouldForceDiscover(notice_level) || updateWarnTimer()) {
            changeToDiscover(false);
        } else if (mLostTimer <= 0.0f && mWarnTimer > static_cast<f32>(*mWarnBlinkTime_s)) {
            finishWarn();
        }
    }

    sead::Vector3f target_pos;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    accessor.getActorMtx().getTranslation(target_pos);
    child->setDynamicParam(target_pos, "TargetPos");

    updateWarnTimerAndNoticeUI();
}

void EnemyWarnNoticeSelect::leave_() {
    getActor()->m93(0, 0.0f);
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
}

void EnemyWarnNoticeSelect::loadParams_() {
    getStaticParam(&mWarnNoticeTime_s, "WarnNoticeTime");
    getStaticParam(&mWarnNoticeTimeRnd_s, "WarnNoticeTimeRnd");
    getStaticParam(&mWarnBlinkTime_s, "WarnBlinkTime");
    getStaticParam(&mLostCounter_s, "LostCounter");
    getStaticParam(&mIsSight_s, "IsSight");
    getStaticParam(&mIsWorry_s, "IsWorry");
    getDynamicParam(&mForceNotice_d, "ForceNotice");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mPenaltyStair2Num_s, "PenaltyStair2Num");
    getStaticParam(&mMaxCountUp_s, "MaxCountUp");
    getStaticParam(&mPenalty_s, "Penalty");
    getStaticParam(&mNoPenaltyNum_s, "NoPenaltyNum");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

bool EnemyWarnNoticeSelect::handleMessage_(const ksys::Message& message) {
    if ((mNoticeReceiver.receive(message) & 1) == 0)
        return false;
    if (!(mNoticeReceiver.mTargetLink == *mTargetActor_d))
        return false;
    if (mNoticeReceiver.mCommand != 2)
        return false;
    mIsWarned = true;
    return true;
}

void EnemyWarnNoticeSelect::finishWarn() {
    setFinished();
}

void EnemyWarnNoticeSelect::getWarnTargetPos(sead::Vector3f* pos) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    accessor.getActorMtx().getTranslation(*pos);
}

bool EnemyWarnNoticeSelect::shouldForceDiscover(s32 notice_level) const {
    if (notice_level == 2)
        return true;
    if (mIsWarned)
        return true;
    return *mForceNotice_d;
}

// NON_MATCHING: the compiler schedules the actor matrix loads after the target accessor is set up
// and keeps one fewer floating-point register (pure instruction scheduling difference).
bool EnemyWarnNoticeSelect::updateWarnTimer() {
    if (mBlinkTimer <= 0.0f) {
        ksys::Timer::update(&mWarnTimer, 1.0f);

        const f32 max_time = static_cast<f32>(*mWarnNoticeTime_s + *mWarnNoticeTimeRnd_s);
        if (mWarnTimer > max_time) {
            f32 notice_time = max_time;
            modifyEnemyNoticeDurationForHardMode(&notice_time);
            mWarnTimer = notice_time;
        }
    } else {
        f32 factor = 1.0f;
        if (auto* awareness = getActor()->getAwareness()) {
            ksys::act::AwarenessSightSensorParam param;
            if (auto* sight = awareness->mSightSensor)
                sight->getParam(&param);

            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(mTargetActor_d, &accessor);
            const sead::Matrix34f& mtx = accessor.getActorMtx();
            const f32 dx = mtx(0, 3) - getActor()->getMtx()(0, 3);
            const f32 dz = mtx(2, 3) - getActor()->getMtx()(2, 3);
            const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);

            f32 f = 0.0f;
            if (distance > 0.0f) {
                f = sead::Mathf::clamp((param.mFarRadius - distance) / param.mFarRadius, 0.0f,
                                       1.0f);
            }
            factor = 1.0f + f * (*mMaxCountUp_s - 1.0f);
        }

        f32 penalty_time = 0.0f;
        const f32 penalty = *mPenalty_s;
        if (penalty >= 0.0f) {
            const s32 count = mCounter - *mNoPenaltyNum_s;
            if (count > 0) {
                const s32 stair2 = *mPenaltyStair2Num_s;
                if (stair2 >= 0 && mCounter > stair2) {
                    const s32 a = mCounter + 1 - stair2;
                    const s32 b = stair2 - count;
                    penalty_time = b + penalty * a * a;
                } else {
                    penalty_time = penalty * count;
                }
            }
        }
        ksys::Timer::update(&mWarnTimer, -(factor + penalty_time));
    }

    return mWarnTimer <= 0.0f;
}

// NON_MATCHING: the compiler assigns the temporary objects (safe string, target position and actor
// accessor) to different stack slots than the original (pure stack layout difference).
void EnemyWarnNoticeSelect::changeToDiscover(bool force) {
    mCounter = 0;

    if (isPlayerProfile(mTargetActor_d)) {
        const s32 state = getActorNoticeState(getActor());
        if (state == 2 || state == 3 || force || mIsWarned) {
            getActor()->m93(4, 0.0f);
            f32 notice_time = 20.0f;
            modifyEnemyNoticeDurationForHardMode(&notice_time);
            mWarnTimer = notice_time;
        }
    }

    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);

    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f target_pos;
    ksys::act::ActorLinkConstDataAccess accessor;
    pack.addActor(*mTargetActor_d, "TargetActor", -1);
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    accessor.getActorMtx().getTranslation(target_pos);
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("発見", &pack);
}

// NON_MATCHING: the compiler assigns the temporary safe string and the actor accessor to different
// stack slots than the original (pure stack layout difference).
void EnemyWarnNoticeSelect::changeToAlertChild() {
    mLostTimer = static_cast<f32>(randomNoticeTime(mLostTimerMin, mLostTimerMax));

    ksys::act::ai::InlineParamPack pack;
    ksys::act::ActorLinkConstDataAccess accessor;
    pack.addActor(*mTargetActor_d, "TargetActor", -1);
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    sead::Vector3f target_pos;
    accessor.getActorMtx().getTranslation(target_pos);
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("警戒", &pack);
}

// NON_MATCHING: the compiler keeps the filter vtable pointer in an extra callee-saved register and
// rematerializes the filter's address for its destructor call (pure register allocation
// difference).
s32 EnemyWarnNoticeSelect::getTargetNoticeLevel() {
    ksys::act::Actor* actor = getActor();
    if (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000))
        return 2;

    ksys::act::AwarenessInstance* awareness = actor->getAwareness();
    if (!awareness)
        return 0;

    s32 level = 0;
    if (*mIsSight_s) {
        IsSameActorLinkAsFilterTargetFilter filter(mTargetActor_d);
        if (auto* sight = awareness->mSightSensor) {
            if (auto* source = sight->getSourcePool().getNextSource(&filter))
                level = source->getNoticeLevel();
        }
        if (level == 2)
            return 2;
    }

    if (*mIsWorry_s) {
        IsSameActorLinkAsFilterTargetFilter filter(mTargetActor_d);
        if (auto* worry = awareness->mWorrySensor) {
            if (auto* source = worry->getSourcePool().getNextSource(&filter))
                level = sead::Mathi::max(level, source->getNoticeLevel());
        }
    }

    return level;
}

// NON_MATCHING: the compiler short-circuits a zero notice level to the notice ratio block and
// assigns the temporary safe string to a different stack slot (pure code generation differences).
void EnemyWarnNoticeSelect::updateWarnTimerAndNoticeUI() {
    const bool is_player = isPlayerProfile(mTargetActor_d);
    const s32 notice_level = getTargetNoticeLevel();

    if (isCurrentChild("発見")) {
        if (mWarnTimer > 0.0f) {
            ksys::Timer::update(&mWarnTimer, -1.0f);
            if (mWarnTimer <= 0.0f) {
                getActor()->m94();
                getActor()->m93(0, 0.0f);
            }
        }
    } else {
        if (!mWasNoticeShown && notice_level != 0) {
            ++mCounter;

            f32 blink_time = sead::Mathf::min(static_cast<f32>(*mWarnBlinkTime_s), mWarnTimer);
            modifyEnemyNoticeDurationForHardMode(&blink_time);
            mWarnTimer = blink_time;
            mWasNoticeShown = notice_level != 0;
        }

        if (is_player) {
            const f32 blink_time = static_cast<f32>(*mWarnBlinkTime_s);
            if (mWarnTimer < blink_time) {
                const f32 ratio =
                    sead::Mathf::clamp((blink_time - mWarnTimer) / blink_time, 0.0f, 1.0f);
                getActor()->m93(3, ratio);
            }
        }
    }

    if (!is_player) {
        getActor()->m94();
        getActor()->m93(0, 0.0f);
    }
}

}  // namespace uking::ai
