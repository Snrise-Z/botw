#include "Game/Actor/AI/aiPreyNormal.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensorParam.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectPrey.h"

namespace uking::ai {

namespace {

/// Returns the code that describes what kind of actor @a link points to.
s32 getTargetType(ksys::act::BaseProcLink* link) {
    if (ksys::act::isGuardianProfile(link))
        return 7;
    if (ksys::act::isEnemyProfile(link))
        return 6;
    if (ksys::act::isWolfOrBear(link))
        return 5;
    if (ksys::act::isPlayerProfile(link))
        return 4;
    if (ksys::act::isNPCProfile(link))
        return 2;
    if (ksys::act::isPreyOrSwarm(link))
        return 1;
    return 3;
}

/// Returns the enemy's target link, or a dummy link if @a enemy does not exist.
ksys::act::BaseProcLink& getEnemyTargetLink(uking::act::Enemy* enemy) {
    if (!enemy)
        return ksys::act::getDummyBaseProcLink();
    return enemy->getTargetInfo().mTargetLink;
}

}  // namespace

PreyNormal::PreyNormal(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mTargetNoticeSender(&getActor()->getMessageTransceiver()),
      mPreyDeadSender(*getActor()) {}

// NON_MATCHING: the original inlines MessageReceiverTargetNotice::~MessageReceiverTargetNotice()
// into this destructor; that destructor is defined out of line, so this one calls it instead.
// Codegen only.
PreyNormal::~PreyNormal() = default;

bool PreyNormal::init_(sead::Heap* heap) {
    applyParams();
    return true;
}

// NON_MATCHING: pure codegen differences. The compiler keeps a different set of values in
// callee-saved registers, reuses the result of hasProc() instead of calling it again, and merges
// or orders the stores differently when resetting timers and clearing members. The control flow,
// the calls and every stored value are identical.
void PreyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    mTargetPos.set(0.0f, 0.0f, 0.0f);
    mAwarenessTarget = nullptr;
    mAwarenessTargetState = -1;
    mTargetType = 0;
    mTargetNoticeLevel = 0.0f;

    mCautionTimer.reset(0.0f, -*mAutoReduceCautionLevelVal_s);
    mAwarenessRangeTimer.reset(30.0f);
    mTargetLostTimer.reset(*mTargetLostTime_s);
    mNewFoodTimer.reset(1.0f, 0.0f);
    mTargetAttentionTimer.reset(-1.0f);
    mEnvWaitTimer.reset(1.0f, 0.0f);
    mTargetLink.reset();
    mPredatorLinkTimer.reset(-1.0f, 0.0f);
    mTargetReactionTimer.reset(-1.0f, 0.0f);
    mForceEscapeSignalTimer.reset(5.0f);
    mSandStormTimer.reset(900.0f);

    if (!mEnemy) {
        setFailed();
        return;
    }

    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    mCharacterPos = cc->getMtx().getTranslation();
    mAwareness = mActor->getAwareness();
    mForceEscape = *mIsEmitForceEscapeSignal_s;
    mIsReceivedForceEscapeSignal = *mIsReceivedForceEscapeSignal_s;
    mIsPositiveAttacker = *mIsPositiveAttacker_s;
    mEnvWaitActive = false;
    mIsRiddenByEnemy = false;

    auto* rideable = mActor->getRideable();
    if (rideable && rideable->getProcLink().mAppliedRideState == 2) {
        if (auto* physics = mActor->getPhysics())
            physics->enableContactLayer(ksys::phys::ContactLayer::SensorAttackEnemy);
        mIsReceivedForceEscapeSignal = false;
        mIsRiddenByEnemy = true;
    }

    if (mIsLocator) {
        mIsLocator = false;
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsInSandstorm);
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAware);
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
        if (mAwareness && mAwareness->mHearingSensor)
            mAwareness->mHearingSensor->mNoiseLevel = 0;
        changeChild("ロケーター待機", nullptr);
        return;
    }

    if (mEnemy->mInterestTargetFlags.isOnBit(4)) {
        auto& player_link = uking::act::PlayerInfo::getSomeProcLink();
        if (mIsRiddenByEnemy && player_link.hasProc()) {
            if (mEnemy) {
                if (player_link.hasProc()) {
                    uking::act::setTargetInfoMaybe(&mEnemy->getTargetInfo(), &player_link, nullptr,
                                                   nullptr);
                    mTargetState = 2;
                    mTargetType = 4;
                }
                mTargetTerrorLevel = 0.0f;
                mTargetNoticeLevel = 0.0f;
            }

            mTargetAttentionTimer.reset(75.0f);
            mTargetPos = uking::act::getPlayerPosition();
            if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle))
                changeToDamageEscapeIfNeeded();
            else
                tryChangeToBattleOrEscape();
            return;
        }

        if (mEnemy) {
            if (player_link.hasProc()) {
                uking::act::setTargetInfoMaybe(&mEnemy->getTargetInfo(), &player_link, nullptr,
                                               nullptr);
                mTargetState = 2;
                mTargetType = 4;
            }
            mTargetTerrorLevel = 0.0f;
            mTargetNoticeLevel = 0.0f;
        }

        mTargetAttentionTimer.reset(75.0f);
        mTargetPos = uking::act::getPlayerPosition();
        tryChangeToEscape();
        return;
    }

    if (!testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle)) {
        tryChangeToRoamImpl();
        return;
    }

    auto* interest_target = &mEnemy->mInterestTargetLink;
    const bool interest_has_proc = interest_target->hasProc();
    const s32 interest_type = interest_has_proc ? getTargetType(interest_target) : 0;

    bool use_interest;
    if (*mIsPositiveAttacker_s) {
        auto* target = &mEnemy->getTargetInfo().mTargetLink;
        if (target->hasProc() && getTargetType(target) > interest_type) {
            use_interest = false;
        } else {
            use_interest = uking::act::isSameAnimalTypeWolfOrBear(mActor, interest_target) ||
                           !interest_has_proc;
        }
    } else {
        use_interest = interest_has_proc;
    }

    if (!use_interest && !mEnemy->getTargetInfo().mTargetLink.hasProc())
        use_interest = true;

    if (use_interest) {
        if (interest_has_proc) {
            uking::act::setTargetInfoMaybe(&mEnemy->getTargetInfo(), interest_target, nullptr,
                                           nullptr);
            mTargetState = 2;
            mTargetType = interest_type;
        }
        mTargetTerrorLevel = 0.0f;
        mTargetNoticeLevel = 0.0f;
        mTargetPos = mEnemy->mInterestTargetMtx.getTranslation();
    } else {
        auto* target = &mEnemy->getTargetInfo().mTargetLink;
        if (target->hasProc()) {
            uking::act::setTargetInfoMaybe(&mEnemy->getTargetInfo(), target, nullptr, nullptr);
            mTargetState = 2;
            mTargetType = getTargetType(target);
        }
        mTargetTerrorLevel = 0.0f;
        mTargetNoticeLevel = 0.0f;
        mTargetPos = mEnemy->getTargetInfo().mPosition;
    }

    mTargetAttentionTimer.reset(75.0f);
    changeToDamageEscapeIfNeeded();
}

void PreyNormal::leave_() {
    clearBoneControlLookAt(mActor);
}

bool PreyNormal::shouldEscapeByOwnReason() {
    return false;
}

bool PreyNormal::changeToDamageEscapeIfNeeded() {
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const f32 dx = mTargetPos.x - actor_pos.x;
    const f32 dy = mTargetPos.y - actor_pos.y;
    const f32 dz = mTargetPos.z - actor_pos.z;
    const f32 distance = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);

    if (isTrackedPlayerInChangeBattleRange() && isInterestTargetReachable() &&
        distance < *mCounterAttackRadius_s &&
        sead::GlobalRandom::instance()->getF32() < *mCounterAttackRate_s && tryChangeToBattle()) {
        auto* child = getCurrentChild();
        if (!child->isFinished() && !child->isFailed())
            return true;
    }

    return changeToDamageEscape();
}

// NON_MATCHING: pure codegen differences. The compiler reuses a single stack slot for both
// temporary SafeStrings passed to isCurrentChild instead of using a separate slot for each, and
// assigns the string pointer and the InlineParamPack base to different callee-saved registers.
// The control flow and every stored value are identical.
bool PreyNormal::tryChangeToEscape() {
    if (!*mIsUseEscapeState_s)
        return tryChangeToRoamImpl();

    if (isCurrentChild("逃走")) {
        if (!isCurrentChild("逃走"))
            return false;
        auto* child = getCurrentChild();
        if (!child->isFinished() && !child->isFailed())
            return false;
    }

    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsInSandstorm);
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
    mSandStormTimer.reset(900.0f);
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsDead);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("逃走", &pack);
    return true;
}

bool PreyNormal::tryChangeToRoam() {
    return tryChangeToRoamImpl();
}

// NON_MATCHING: pure codegen differences. The compiler merges adjacent stores when clearing
// mTargetState/mTargetType and when writing the position vector, and reuses a single stack slot
// for both temporary SafeStrings passed to isCurrentChild, so the frame is 8 bytes smaller. The
// control flow and every stored value are identical.
bool PreyNormal::tryChangeToRoamImpl() {
    if (isCurrentChild("徘徊")) {
        if (!isCurrentChild("徘徊"))
            return false;
        auto* child = getCurrentChild();
        if (!child->isFinished() && !child->isFailed())
            return false;
    }

    if (auto* enemy = mEnemy) {
        auto& target_info = enemy->getTargetInfo();
        target_info.mTargetLink.reset();
        target_info.mState = 0;
        mTargetState = -1;
        mTargetType = 0;
        mTargetTerrorLevel = 0.0f;
        mTargetNoticeLevel = 0.0f;
    }

    mFoodLink.reset();

    mRoamTimer.reset(sead::GlobalRandom::instance()->getF32Range(630.0f, 1050.0f));

    const auto* prey = mActor->getParam()->getRes().mGParamList->getPrey();
    if (prey)
        mNewFoodTimer.reset(prey->mWaitTimeForStartEat.ref(), -1.0f);
    else
        mNewFoodTimer.reset(1.0f, 0.0f);

    mIsReceivedForceEscapeSignal = *mIsReceivedForceEscapeSignal_s;
    mIsPositiveAttacker = *mIsPositiveAttacker_s;

    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsInSandstorm);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAware);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);

    auto* physics = mActor->getPhysics();
    if (physics && mActor->getRideable())
        physics->disableContactLayer(ksys::phys::ContactLayer::SensorAttackEnemy);

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "CentralPos", -1);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("徘徊", &pack);
    return true;
}

// NON_MATCHING: pure codegen differences. The compiler emits the square roots as calls to the
// math library instead of inline hardware instructions, lays out the awareness-reaction branches
// in a different order, merges the repeated target-link check before the enemy target info is
// updated, uses the unordered form of the timer epsilon comparisons, and allocates registers and
// stack slots differently throughout the function.
void PreyNormal::calc_() {
    if (!mActor->getCharacterController()) {
        setFailed();
        return;
    }

    if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsAware) &&
        mCautionTimer.value > sead::Mathf::epsilon()) {
        mCautionTimer.update();
    }

    updateAwarenessTarget();

    if (shouldEscapeAndSetTargetPos()) {
        tryChangeToEscape();
        mForceEscape = false;
    } else if (mNoticeReceiver.mReceived) {
        if (mNoticeReceiver.getTargetLink().hasProc()) {
            mTargetLink = mNoticeReceiver.getTargetLink();
            mTargetReactionTimer.reset(sead::GlobalRandom::instance()->getF32Range(10.0f, 30.0f));
        }

        // Reset the receiver through its base so resetPayload goes through the receiver's vtable.
        uking::act::MessageReceiverLink& receiver = mNoticeReceiver;
        receiver.mReceived = false;
        receiver.mLink.reset();
        receiver.resetPayload();
    } else if (mTargetLink.hasProc()) {
        mTargetReactionTimer.update();
        if (mTargetReactionTimer.value <= sead::Mathf::epsilon()) {
            s32 type = 0;
            if (mTargetLink.hasProc())
                type = getTargetType(&mTargetLink);

            if (mEnemy) {
                if (mTargetLink.hasProc()) {
                    uking::act::setTargetInfoMaybe(&mEnemy->getTargetInfo(), &mTargetLink, nullptr,
                                                   nullptr);
                    mTargetState = 3;
                    mTargetType = type;
                } else {
                    mTargetState = 3;
                    mTargetType = 3;
                    mEnemy->getTargetInfo().mTargetLink.reset();
                    mEnemy->getTargetInfo().mState = 0;
                    mTargetAttentionTimer.reset(30.0f);
                }

                mTargetTerrorLevel = 0.0f;
                mTargetNoticeLevel = 0.0f;
            }

            mTargetLink.reset();
            mTargetReactionTimer.reset(-1.0f, 0.0f);
            mIsPositiveAttacker = false;

            if (!*mIsPositiveAttacker_s) {
                tryChangeToEscape();
                mForceEscape = false;
            } else {
                tryChangeToNotice();
            }
        }
    } else if (mAwarenessTargetState != -1) {
        if (mAwarenessTargetState == 0) {
            tryChangeToTargetReaction();
        } else if (mAwarenessTarget->getNoticeLevel() == 1) {
            if (isChangeable()) {
                if (isCurrentChild("ロケーター待機"))
                    tryChangeToNotice();
                else
                    changeToTurnAroundChild();
            }
        } else if (mAwarenessTarget->getNoticeLevel() == 2) {
            tryChangeToTargetReaction();
        }
    }

    if (isCurrentChild("逃走") || isCurrentChild("ダメージ逃走")) {
        getCurrentChild()->setDynamicParam(mTargetPos, "TargetPos");

        if (getCurrentChild()->isFinished())
            tryChangeToRoam();
        else if (getCurrentChild()->isFailed())
            tryChangeToEscape();
    } else if (isCurrentChild("ふり向き")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            tryChangeToRoam();
    } else if (isCurrentChild("気づき")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            tryChangeToBattleOrEscape();
    } else if (isCurrentChild("注目")) {
        auto* source = selectThreatSourceMaybe();
        if (source) {
            mTargetPos = source->getMtx().getTranslation();

            ksys::act::BaseProcLink& link = source->getTargetLink();
            if (mEnemy) {
                if (link.hasProc()) {
                    uking::act::setTargetInfoMaybe(&mEnemy->getTargetInfo(), &link, nullptr,
                                                   nullptr);
                    mTargetState = 2;
                    mTargetType = getTargetType(&link);
                }

                mTargetTerrorLevel = 0.0f;
                mTargetNoticeLevel = 0.0f;
            }

            mTargetAttentionTimer.reset(30.0f);
            tryChangeToNotice();
        } else {
            ksys::act::BaseProcLink& link = getEnemyTargetLink(mEnemy);

            // The prey only hears the enemy while it is still inside the sight cone; otherwise
            // the target is considered lost.
            bool in_sight = false;
            if (link.hasProc()) {
                const sead::Vector3f body_pos = mAwareness->mBodyMtx.getTranslation();
                sead::Vector3f dir(mTargetPos.x - body_pos.x, mTargetPos.y - body_pos.y,
                                   mTargetPos.z - body_pos.z);
                const f32 distance = dir.length();
                if (distance > 0.0f) {
                    const f32 inv_distance = 1.0f / distance;
                    dir.x *= inv_distance;
                    dir.y *= inv_distance;
                    dir.z *= inv_distance;
                }

                ksys::act::AwarenessSightSensorParam sight_param;
                if (mAwareness->mSightSensor)
                    mAwareness->mSightSensor->getParam(&sight_param);

                const sead::Vector3f forward = mActor->getMtx().getBase(2);
                const f32 dot = dir.x * forward.x + dir.y * forward.y + dir.z * forward.z;

                in_sight = distance <= sight_param.mRadius && dot >= sight_param.mConeCos &&
                           mEnemy->getTargetInfo().mState != 1;
            }

            if (in_sight) {
                if (mTargetLostTimer.value < *mTargetLostTime_s)
                    mTargetLostTimer.reset(*mTargetLostTime_s);

                const sead::Vector3f body_pos = mAwareness->mBodyMtx.getTranslation();
                sead::Vector3f dir(mTargetPos.x - body_pos.x, mTargetPos.y - body_pos.y,
                                   mTargetPos.z - body_pos.z);
                const f32 distance = dir.length();

                ksys::act::AwarenessHearingSensorParam hearing_param;
                if (mAwareness->mHearingSensor)
                    mAwareness->mHearingSensor->getParam(&hearing_param);

                if (distance <= hearing_param.mRadius) {
                    tryChangeToBattleOrEscape();
                } else if (isPlayerAimingOrThrowingInRange(&link)) {
                    tryChangeToEscape();
                } else if (getCurrentChild()->isFinished() || getCurrentChild()->isFailed()) {
                    tryChangeToAttention();
                }
            } else {
                mTargetLostTimer.update();
                if (mTargetLostTimer.value <= sead::Mathf::epsilon())
                    tryChangeToRoam();
            }
        }
    } else if (isCurrentChild("威嚇")) {
        getCurrentChild()->setDynamicParam(mTargetPos, "TargetPos");

        if (!getEnemyTargetLink(mEnemy).hasProc()) {
            tryChangeToRoam();
        } else {
            auto* child = getCurrentChild();
            if (child->isFinished() || child->isFailed())
                tryChangeToRoam();
        }
    } else if (isCurrentChild("ターゲット通知")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            tryChangeToBattleOrEscape();
    } else if (isCurrentChild("戦闘")) {
        getCurrentChild()->setDynamicParam(mTargetPos, "TargetPos");

        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            ksys::act::BaseProcLink& link = getEnemyTargetLink(mEnemy);
            if (!link.hasProc())
                tryChangeToRoam();
            else
                tryChangeToEscape();
        } else {
            const sead::Vector3f& pos = mActor->getMtx().getTranslation();
            const f32 dx = mBattleStartPos.x - pos.x;
            const f32 dz = mBattleStartPos.z - pos.z;
            const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);

            ksys::act::BaseProcLink& link = getEnemyTargetLink(mEnemy);
            const bool no_entry = isPosInNoEntryArea(mEnemy->getTargetInfo().mPosition);
            if (distance > 85.0f || !link.hasProc() || !isInterestTargetReachable() || no_entry) {
                if (!link.hasProc())
                    tryChangeToRoam();
                else
                    tryChangeToEscape();
            }
        }
    } else if (isCurrentChild("興味対象発見")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            mFoodLink.reset();
            tryChangeToRoam();
        }
    } else if (isWandering()) {
        if (updateNewFoodTimerAndCheckExpired()) {
            changeToFindInterestTargetChild();
        } else if (isCurrentChild("徘徊")) {
            mRoamTimer.update();

            auto* child = getCurrentChild();
            if (child->isFinished() || child->isFailed())
                tryChangeToRoam();
        }
    }

    updateAwarenessSensorRange();

    if (!*mIsEmitForceEscapeSignal_s)
        return;

    if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsInSandstorm)) {
        if (mSandStormTimer.value > sead::Mathf::epsilon()) {
            mSandStormTimer.update();

            if (mAwareness) {
                u8 flags = static_cast<u8>(mAwareness->mEventFlags);
                if (mForceEscape)
                    flags |= 0x40;
                else
                    flags &= 0xbf;
                mAwareness->mEventFlags = static_cast<s8>(flags);
            }
        }
    }

    if (auto* holder = mActor->getAwarenessSourceHolder()) {
        if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsInSandstorm)) {
            holder->getSource()->setParamValue(1, 0.0f);
            mForceEscape = *mIsEmitForceEscapeSignal_s;
        } else if (mForceEscape && mSandStormTimer.value > sead::Mathf::epsilon()) {
            holder->getSource()->setParamValue(1, 0.75f);
        }
    }

    if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsInSandstorm)) {
        mForceEscape = *mIsEmitForceEscapeSignal_s;
    } else if (mForceEscape && mSandStormTimer.value > sead::Mathf::epsilon()) {
        mForceEscapeSignalTimer.update();
        if (mForceEscapeSignalTimer.value <= sead::Mathf::epsilon()) {
            mForceEscapeSignalTimer.reset(5.0f);

            if (mAwareness)
                uking::act::sendMessageToAwarePrey(mActor, 30.0f, &mPreyDeadSender, &mTargetPos, 3);
        }
    }
}

void PreyNormal::loadParams_() {
    getStaticParam(&mChangeBattleStateRadius_s, "ChangeBattleStateRadius");
    getStaticParam(&mCounterAttackRadius_s, "CounterAttackRadius");
    getStaticParam(&mCounterAttackRate_s, "CounterAttackRate");
    getStaticParam(&mAddCautionLevelVal_s, "AddCautionLevelVal");
    getStaticParam(&mAutoReduceCautionLevelVal_s, "AutoReduceCautionLevelVal");
    getStaticParam(&mLimitOverReduceCautionLevelVal_s, "LimitOverReduceCautionLevelVal");
    getStaticParam(&mAwnRangeScaleWhenAttention_s, "AwnRangeScaleWhenAttention");
    getStaticParam(&mTargetLostTime_s, "TargetLostTime");
    getStaticParam(&mAllowRoarRadius_s, "AllowRoarRadius");
    getStaticParam(&mEscapeWaterFlowLimit_s, "EscapeWaterFlowLimit");
    getStaticParam(&mNewFoodAddTime_s, "NewFoodAddTime");
    getStaticParam(&mIsUseEscapeState_s, "IsUseEscapeState");
    getStaticParam(&mIsPositiveAttacker_s, "IsPositiveAttacker");
    getStaticParam(&mIsSearchTarget_s, "IsSearchTarget");
    getStaticParam(&mIsEmitForceEscapeSignal_s, "IsEmitForceEscapeSignal");
    getStaticParam(&mIsReceivedForceEscapeSignal_s, "IsReceivedForceEscapeSignal");
    getStaticParam(&mIsCheckSandStorm_s, "IsCheckSandStorm");
    getMapUnitParam(&mIsLocatorCreate_m, "IsLocatorCreate");
    getMapUnitParam(&mEnableNoEntryAreaCheck_m, "EnableNoEntryAreaCheck");
}

bool PreyNormal::IsPlayerActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    return ksys::act::isPlayerProfile(&source->getTargetLink());
}

}  // namespace uking::ai
