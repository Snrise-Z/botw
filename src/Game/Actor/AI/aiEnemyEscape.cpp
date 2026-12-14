#include "Game/Actor/AI/aiEnemyEscape.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

EnemyEscape::EnemyEscape(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyEscape::~EnemyEscape() = default;

void EnemyEscape::resetTimers() {
    mTumbleTimer.reset(
        static_cast<f32>(*mTumbleTime_s) - static_cast<f32>(*mTumbleRand_s) * 0.5f +
        static_cast<f32>(static_cast<s32>(static_cast<f32>(*mTumbleRand_s) *
                                          sead::GlobalRandom::instance()->getF32())));

    mEscapeTimer.reset(
        static_cast<f32>(*mEscapeTime_s) - static_cast<f32>(*mEscapeRand_s) * 0.5f +
        static_cast<f32>(static_cast<s32>(static_cast<f32>(*mEscapeRand_s) *
                                          sead::GlobalRandom::instance()->getF32())));
}

void EnemyEscape::loadParams_() {
    if (!mActor->getParam())
        return;

    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTumbleTime_s, "TumbleTime");
    getStaticParam(&mTumbleRand_s, "TumbleRand");
    getStaticParam(&mEscapeTime_s, "EscapeTime");
    getStaticParam(&mEscapeRand_s, "EscapeRand");
    getStaticParam(&mEscapeDist_s, "EscapeDist");

    resetTimers();
}

// NON_MATCHING: pure codegen difference. The two floats written by each timer reset are stored in
// the opposite order and are not merged into a single store group, and one float-to-integer
// conversion is scheduled a step earlier near the end of the function. The same code matches in
// loadParams_.
void EnemyEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);

    if (uking::act::isBlownOffDamageType(mActor) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::Reacting)) {
        {
            const sead::Vector3f target_pos = *mTargetPos_d;
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("逃走移動", &pack);
        }

        if (mEscapeTimer.value <= sead::Mathf::epsilon()) {
            setFinished();
        } else {
            sead::Vector3f diff = *mTargetPos_d;
            diff -= mActor->getMtx().getTranslation();
            diff.y = 0.0f;
            if (diff.length() <= *mEscapeDist_s)
                return;
            if (mTumbled)
                setFinished();
        }
    } else {
        mTumbled = false;
        resetTimers();

        const sead::Vector3f target_pos = *mTargetPos_d;
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("逃走移動", &pack);
    }
}

bool EnemyEscape::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

// NON_MATCHING: pure codegen difference. As in enter_, the two floats written by each timer reset
// are stored in the opposite order and are not merged into a single store group. Everything else,
// including the control flow and the function size, matches.
void EnemyEscape::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("こける")) {
            const sead::Vector3f target_pos = *mTargetPos_d;
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("逃走移動", &pack);
            return;
        }
        if (isCurrentChild("逃走移動")) {
            if (getCurrentChild()->isFailed()) {
                setFailed();
                return;
            }
        }
    }

    if (!isCurrentChild("逃走移動"))
        return;

    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    mTumbleTimer.update();

    if (getCurrentChild()->isChangeable() && mTumbleTimer.value <= sead::Mathf::epsilon() &&
        !mTumbled) {
        mTumbled = true;
        changeChild("こける");
        return;
    }

    mEscapeTimer.update();
    if (mEscapeTimer.value <= sead::Mathf::epsilon()) {
        setFinished();
        mTumbled = false;
        resetTimers();
        return;
    }

    sead::Vector3f diff = *mTargetPos_d;
    diff -= mActor->getMtx().getTranslation();
    diff.y = 0.0f;
    if (diff.length() <= *mEscapeDist_s || !mTumbled)
        return;

    setFinished();
    mTumbled = false;
    resetTimers();
}

}  // namespace uking::ai
