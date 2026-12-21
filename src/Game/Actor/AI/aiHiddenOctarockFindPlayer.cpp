#include "Game/Actor/AI/aiHiddenOctarockFindPlayer.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

HiddenOctarockFindPlayer::HiddenOctarockFindPlayer(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HiddenOctarockFindPlayer::~HiddenOctarockFindPlayer() = default;

bool HiddenOctarockFindPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HiddenOctarockFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 lost_timer = *mLostTimer_s;
    const s32 lost_timer_max = static_cast<s32>(lost_timer * 1.1f);
    mLostTimerMin = sead::Mathi::min(lost_timer, lost_timer_max);
    mLostTimerMax = sead::Mathi::max(lost_timer, lost_timer_max);
    s32 value = mLostTimerMin;
    if (mLostTimerMax != mLostTimerMin)
        value = sead::GlobalRandom::instance()->getU32(mLostTimerMax - mLostTimerMin) + value;
    mLostTimer = static_cast<f32>(value);

    const s32 notice_delay = static_cast<s32>(*mNoticeDelayTime_s);
    const s32 notice_delay_max = static_cast<s32>(*mNoticeDelayTime_s * 1.1f);
    mNoticeDelayMin = sead::Mathi::min(notice_delay, notice_delay_max);
    mNoticeDelayMax = sead::Mathi::max(notice_delay, notice_delay_max);
    value = mNoticeDelayMin;
    if (mNoticeDelayMax != mNoticeDelayMin)
        value = sead::GlobalRandom::instance()->getU32(mNoticeDelayMax - mNoticeDelayMin) + value;
    mNoticeDelay = static_cast<f32>(value);

    if (isTargetFarAndHidden()) {
        changeToApproach();
        return;
    }

    changeChild("戦闘", nullptr);
}

// NON_MATCHING: codegen only. The three components of the actor position passed to the
// visibility check are stored with a store-pair instead of one by one; the value, the calls and
// the branches are the same.
bool HiddenOctarockFindPlayer::isTargetFarAndHidden() {
    const f32 actor_x = mActor->getMtx().m[0][3];
    const f32 actor_y = mActor->getMtx().m[1][3];
    const f32 actor_z = mActor->getMtx().m[2][3];

    // The original round-trips the index through a float before passing it on.
    const f32 weapon_idx = *mWeaponIdx_s;
    const f32 attack_range = uking::act::getWeaponAttackRange(mActor, static_cast<s32>(weapon_idx));

    const sead::Vector3f* target_pos = getEnemyTargetPos(mActor);
    const f32 dx = target_pos->x - actor_x;
    const f32 dy = target_pos->y - actor_y;
    const f32 dz = target_pos->z - actor_z;
    const f32 distance = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);

    if (distance >= attack_range + *mFarDist_s)
        return !visibilityCheckMaybe(mActor->getMtx().getTranslation(), *mActorRadius_s);

    return false;
}

void HiddenOctarockFindPlayer::changeToApproach() {
    s32 value = mNoticeDelayMin;
    if (mNoticeDelayMax != mNoticeDelayMin)
        value = sead::GlobalRandom::instance()->getU32(mNoticeDelayMax - mNoticeDelayMin) + value;
    mNoticeDelay = static_cast<f32>(value);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("近づき", &pack);
}

// NON_MATCHING: codegen only. The child's vtable pointer is reloaded after the state-check branch
// instead of before it, and the actor position passed to the visibility check is stored with a
// store-pair instead of one by one; the calls, the values and the control flow are the same.
void HiddenOctarockFindPlayer::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
        } else if (isCurrentChild("近づき")) {
            const sead::Vector3f pos = mActor->getMtx().getTranslation();
            if (visibilityCheckMaybe(pos, *mActorRadius_s)) {
                changeToNoticeChild();
            } else {
                mActor->requestNoticeUIState(0, 0.0f);
                changeChild("隠れる", nullptr);
            }
        } else if (isCurrentChild("気づき")) {
            mActor->requestNoticeUIState(0, 0.0f);
            changeChild("隠れる", nullptr);
        } else if (isTargetFarAndHidden()) {
            changeToApproach();
        } else {
            changeChild("戦闘", nullptr);
        }
    } else if (child->isChangeable()) {
        if (mLostTimer <= 0.0f && !isCurrentChild("近づき")) {
            setFailed();
            return;
        }

        if (isCurrentChild("戦闘")) {
            if (isTargetFarAndHidden())
                changeToApproach();
        } else {
            // The remaining states — "近づき" in particular — need no change.
            isCurrentChild("近づき");
        }
    }

    const f32 actor_x = mActor->getMtx().m[0][3];
    const f32 actor_z = mActor->getMtx().m[2][3];

    f32 worry_radius = 0.0f;
    if (auto* awareness = mActor->getAwareness()) {
        ksys::act::AwarenessWorrySensorParam param;
        if (awareness->mWorrySensor && awareness->mWorrySensor->getParam(&param))
            worry_radius = param.mRadius;
    }

    const sead::Vector3f* target_pos = getEnemyTargetPos(mActor);
    const f32 dx = target_pos->x - actor_x;
    const f32 dz = target_pos->z - actor_z;
    const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);

    f32& lost_timer = mLostTimer;
    if (distance <= worry_radius + *mLostDistOffset_s) {
        s32 value = mLostTimerMin;
        if (mLostTimerMax != mLostTimerMin)
            value = sead::GlobalRandom::instance()->getU32(mLostTimerMax - mLostTimerMin) + value;
        lost_timer = static_cast<f32>(value);
    } else {
        ksys::Timer::update(&lost_timer, -1.0f);
    }
}

void HiddenOctarockFindPlayer::changeToNoticeChild() {
    mActor->requestNoticeUIState(4, 0.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("気づき", &pack);
}

void HiddenOctarockFindPlayer::leave_() {
    mActor->requestNoticeUIState(0, 0.0f);
}

bool HiddenOctarockFindPlayer::isChangeable() const {
    if (!ksys::act::ai::Ai::isChangeable())
        return false;

    return !isCurrentChild("近づき");
}

void HiddenOctarockFindPlayer::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mActorRadius_s, "ActorRadius");
    getStaticParam(&mLostDistOffset_s, "LostDistOffset");
    getStaticParam(&mNoticeDelayTime_s, "NoticeDelayTime");
}

}  // namespace uking::ai
