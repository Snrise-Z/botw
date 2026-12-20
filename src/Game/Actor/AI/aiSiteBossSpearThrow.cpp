#include "Game/Actor/AI/aiSiteBossSpearThrow.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SiteBossSpearThrow::SiteBossSpearThrow(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SiteBossSpearThrow::~SiteBossSpearThrow() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const sead::SafeString parts_name("Spear");
        ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), parts_name);
    }
}

// NON_MATCHING: only code generation differs. This build emits an extra vtable store for the
// ActorInstParams local (the base InstParamPack constructor's store is not folded into the derived
// one) and schedules the instructions that build the temporary "Spear" string around the parts
// actor lookup in a different order; the same calls are made with the same values.
bool SiteBossSpearThrow::init_(sead::Heap* heap) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        auto* parts = enemy->getPartsActorList();
        if (!ksys::act::getActorPartsActor(parts, "Spear").hasProc()) {
            ksys::act::addActorPartsActorRef(parts, "Spear", heap);

            s32 num_dead_blights = uking::act::getNumberOfDeadBlights();
            if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor)) {
                const u32 scale_type = site_boss->mStrengthScaleType & ~3u;
                if (scale_type == 4)
                    num_dead_blights = 3;
                else if (scale_type == 8)
                    num_dead_blights = 4;
            }

            const s32 power_bonus = *mAddAttackPower_s * num_dead_blights;
            const s32 attack_power = *mAttackPower_s + power_bonus;
            const s32 at_min_damage = *mAtMnDamage_s + power_bonus;

            uking::act::ActorInstParams params;
            params->add(attack_power, "AttackPower");
            params->add(1.0f, "ScaleTime");
            ksys::act::ActorCreator::addScale(params, 1.0f);
            params->add(at_min_damage, "AtMinDamage");

            auto* actor = ksys::act::ActorCreator::instance()->createActor(
                mThrowActorName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
                &params, true, false);
            if (!actor)
                return true;

            actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsNoSystemDelete);
            ksys::act::setActorPartsActor(parts, "Spear", actor);
            actor->clearFadeInCreate();
        }
    }

    return true;
}

// NON_MATCHING: only code generation differs. The compiler keeps the spear state bytes in
// different registers and addresses them with a different combination of base and offset; the
// flags that are backed up, set and restored are the same.
void SiteBossSpearThrow::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const sead::SafeString parts_name("Spear");
        auto* parts = enemy->getPartsActorList();
        if (ksys::act::getActorPartsActor(parts, parts_name).hasProc()) {
            changeToThrow(false);
        } else {
            if (!mProcHandle.isAllocatedOrFailed()) {
                requestCreateBlightScaledAttackActor(this);
            } else if (mProcHandle.hasProcCreationFailed()) {
                mProcHandle.deleteProcIfFailed();
                requestCreateBlightScaledAttackActor(this);
            }

            changeChild("生成待ち", nullptr);
            mTimer.reset(30.0f);
        }
    }

    if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor)) {
        auto& state = site_boss->mSpearState;
        if (!state.mAreFlagsSaved) {
            state.mSavedFlags = state.mFlags;
            state.mAreFlagsSaved = true;
        }
        state.mFlags |= static_cast<u8>(uking::act::SiteBoss::SpearState::Flag::IsSpearInUse);
    }
}

// NON_MATCHING: only code generation differs. The compiler assigns the parts actor accessor and
// the temporary "Spear" string to different stack slots and orders the stores that zero the
// accessor differently; the same calls are made in the same order.
void SiteBossSpearThrow::leave_() {
    if (mProcHandle.isAllocatedOrFailed())
        mProcHandle.deleteProc();

    if (isActorGoingBackToRootAi()) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            const sead::SafeString parts_name("Spear");
            ksys::act::ActorLinkConstDataAccess accessor;
            auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), parts_name);
            ksys::act::acquireActor(&link, &accessor);
            if (accessor.hasProc() && accessor.isStateCalc())
                accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }

    if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor)) {
        auto& state = site_boss->mSpearState;
        if (state.mAreFlagsSaved) {
            state.mFlags = state.mSavedFlags;
            state.mAreFlagsSaved = false;
        }
    }
}

void SiteBossSpearThrow::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMnDamage_s, "AtMnDamage");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mThrowActorName_s, "ThrowActorName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossSpearThrow::isChangeable() const {
    return true;
}

bool SiteBossSpearThrow::isFailed() const {
    if (!getCurrentChild())
        return false;

    return getCurrentChild()->isFailed();
}

bool SiteBossSpearThrow::isFinished() const {
    if (!getCurrentChild())
        return false;

    return getCurrentChild()->isFinished();
}

// NON_MATCHING: only code generation differs. The compiler selects the conditional handle with a
// conditional move instead of setting up the call in both branches, and keeps the index of the
// parameter pack cleanup loop in the other register; the parameter pack contents and the child
// that is changed to are identical.
void SiteBossSpearThrow::changeToThrow(bool pass_proc_handle) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addPointer(pass_proc_handle ? &mProcHandle : nullptr, "IgniteBaseProcHandle",
                    ksys::AIDefParamType::BaseProcHandle, -1);
    changeChild("投げる", &pack);
}

// NON_MATCHING: only code generation differs. The compiler materialises the temporary "Spear"
// string before the parts actor pointer is computed; the calls, the stored values and the
// conditions are identical.
void SiteBossSpearThrow::calc_() {
    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    const sead::Vector3f target_pos = *mTargetPos_d;
    child->setDynamicParam(target_pos, "TargetPos");

    if (isCurrentChild("生成待ち")) {
        mTimer.update();

        // The original does not check whether the cast to Enemy succeeded.
        auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
        auto* parts = enemy->getPartsActorList();
        if (ksys::act::getActorPartsActor(parts, "Spear").hasProc()) {
            changeToThrow(false);
            return;
        }

        if (!mProcHandle.isAllocatedOrFailed()) {
            requestCreateBlightScaledAttackActor(this);
        } else if (mProcHandle.hasProcCreationFailed()) {
            mProcHandle.deleteProcIfFailed();
            requestCreateBlightScaledAttackActor(this);
        }

        if (mProcHandle.isAllocatedOrFailed() && mProcHandle.isProcReady()) {
            if (auto* actor = sead::DynamicCast<ksys::act::Actor>(mProcHandle.getProc())) {
                actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsNoSystemDelete);
                actor->clearFadeInCreate();
                ksys::act::setActorPartsActor(parts, "Spear", actor);
                changeToThrow(true);
                return;
            }
        }

        if (mTimer.value <= sead::Mathf::epsilon()) {
            setFailed();
            return;
        }
    }

    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed())
            setFailed();
        else
            setFinished();
    }
}

}  // namespace uking::ai
