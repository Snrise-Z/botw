#include "Game/Actor/AI/aiPreyNormal.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensorParam.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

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

PreyNormal::PreyNormal(const InitArg& arg) : ksys::act::ai::Ai(arg), mPreyDeadSender(*getActor()) {}

PreyNormal::~PreyNormal() = default;

bool PreyNormal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PreyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void PreyNormal::leave_() {
    ksys::act::ai::Ai::leave_();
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
        mTimer110.value > sead::Mathf::epsilon()) {
        mTimer110.update();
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
            mFlag270 = false;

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
            const f32 dx = mPosition190.x - pos.x;
            const f32 dz = mPosition190.z - pos.z;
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
            mTimer11c.update();

            auto* child = getCurrentChild();
            if (child->isFinished() || child->isFailed())
                tryChangeToRoam();
        }
    }

    updateAwarenessSensorRange();

    if (!*mIsEmitForceEscapeSignal_s)
        return;

    if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsInSandstorm)) {
        if (mTimer334.value > sead::Mathf::epsilon()) {
            mTimer334.update();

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
        } else if (mForceEscape && mTimer334.value > sead::Mathf::epsilon()) {
            holder->getSource()->setParamValue(1, 0.75f);
        }
    }

    if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsInSandstorm)) {
        mForceEscape = *mIsEmitForceEscapeSignal_s;
    } else if (mForceEscape && mTimer334.value > sead::Mathf::epsilon()) {
        mTimer328.update();
        if (mTimer328.value <= sead::Mathf::epsilon()) {
            mTimer328.reset(5.0f);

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

}  // namespace uking::ai
