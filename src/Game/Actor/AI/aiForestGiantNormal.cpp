#include "Game/Actor/AI/aiForestGiantNormal.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiTargetInfo.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {
/// Sent when an enemy enters the area that owns this AI's actor.
constexpr u32 cEnemyAreaEnterMessageType = 0x3000015;
/// Sent when an enemy leaves that area.
constexpr u32 cEnemyAreaLeaveMessageType = 0x3000016;
}  // namespace

ForestGiantNormal::ForestGiantNormal(const InitArg& arg) : EnemyNormal(arg) {}

ForestGiantNormal::~ForestGiantNormal() = default;

bool ForestGiantNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

// NON_MATCHING: codegen only. The compiler orders the timer bound updates differently before the
// base call; the same values are written before EnemyNormal::enter_ is called.
void ForestGiantNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    mIgnoreTerrorTimerMin = 120;
    mIgnoreTerrorTimerMax = 120;
    mIgnoreTerrorTimer = 0.0f;

    EnemyNormal::enter_(params);

    mIsOutsideArea = false;
}

void ForestGiantNormal::leave_() {
    EnemyNormal::leave_();
}

void ForestGiantNormal::loadParams_() {
    EnemyNormal::loadParams_();
    getStaticParam(&mSleepingHearAwnRatio_s, "SleepingHearAwnRatio");
}

// NON_MATCHING: codegen only. The compiler merges the three repeated actor type checks in the
// life gage update into a single check and picks different registers for the area flag address;
// the calls, conditions and stored life gage values are identical.
void ForestGiantNormal::calc_() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        f32& timer = mIgnoreTerrorTimer;
        if (!enemy->isWeaponEquipped(0)) {
            ksys::Timer::update(&timer, -1.0f);
        } else {
            s32 value = mIgnoreTerrorTimerMin;
            if (mIgnoreTerrorTimerMax != mIgnoreTerrorTimerMin) {
                value = static_cast<s32>(sead::GlobalRandom::instance()->getU32(
                            mIgnoreTerrorTimerMax - mIgnoreTerrorTimerMin)) +
                        value;
            }
            timer = static_cast<f32>(value);
        }
    }

    // The area-leave reaction only applies while the AI is idling in one of its wait or lost
    // states. A child that is still running and cannot be changed skips the area handling.
    auto* child = getCurrentChild();
    bool is_waiting_or_lost = false;
    bool is_child_locked = false;
    if (child->isFinished() || child->isFailed()) {
        is_waiting_or_lost = isCurrentChild("待機") || isCurrentChild("初期待機") ||
                             isCurrentChild("諦め") || isCurrentChild("見失い");
    } else if (child->isChangeable()) {
        if (!isCurrentChild("暗闇目覚め"))
            is_waiting_or_lost = isCurrentChild("待機") || isCurrentChild("初期待機") ||
                                 isCurrentChild("諦め") || isCurrentChild("見失い");
    } else {
        is_child_locked = true;
    }

    if (is_child_locked) {
        EnemyNormal::calc_();
    } else if (is_waiting_or_lost && mIsOutsideArea) {
        EnemyNormal::calc_();
        if (child == getCurrentChild()) {
            mStateFlags &= ~0x8;
            changeChild("暗闇目覚め", nullptr);
        }
        mIsOutsideArea = false;
    } else {
        mIsOutsideArea = false;
        EnemyNormal::calc_();
    }

    if (isCurrentChild("プレイヤー発見") || isCurrentChild("攻撃反応") || isCurrentChild("怒り") ||
        isCurrentChild("見失い")) {
        if (isPlayerFartherThan100(getActor())) {
            if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor()))
                enemy->mLifeGageState = 1;
        } else {
            if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor()))
                enemy->mLifeGageState = 4;
        }
    } else {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor()))
            enemy->mLifeGageState = 1;
    }
}

bool ForestGiantNormal::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cEnemyAreaEnterMessageType) {
        mIsOutsideArea = false;
        return false;
    }
    if (message.getType().value == cEnemyAreaLeaveMessageType) {
        mIsOutsideArea = true;
        return false;
    }
    return EnemyNormal::handleMessage_(message);
}

void ForestGiantNormal::changeToInitialState() {
    if (getActor()->getRootAi()->getI() == 5) {
        EnemyNormal::changeToInitialState();
        return;
    }

    ksys::act::ai::InlineParamPack params;
    sead::Vector3f center_pos;
    getTerritoryCenterPos(&center_pos);
    params.addVec3(center_pos, "CentralPos", -1);
    changeChild("初期待機", &params);
}

bool ForestGiantNormal::isWaiting() {
    if (isCurrentChild("初期待機"))
        return true;
    return EnemyNormal::isWaiting();
}

void ForestGiantNormal::getNextStateOnChildEnd(NextState& out) {
    EnemyNormal::getNextStateOnChildEnd(out);

    if (out.state == 0 && isCurrentChild("プレイヤー発見"))
        out.state = 3;
}

bool ForestGiantNormal::overrideNextState(NextState& out) {
    if (out.state != 3)
        return false;

    const sead::Vector3f* pos = getEnemyNoticePos(getActor());
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*pos, "TargetPos", -1);
    changeChild("プレイヤー見失い", &params);
    return true;
}

bool ForestGiantNormal::findTerrorSource(TargetInfo* target, NextState& next) {
    if (!EnemyNormal::findTerrorSource(target, next))
        return false;

    if (mIgnoreTerrorTimer <= 0.0f)
        return true;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor())) {
        if (target->mLink && *enemy->getWeaponSlots() == *target->mLink)
            return false;
    }

    return true;
}

}  // namespace uking::ai
