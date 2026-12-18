#include "Game/Actor/AI/aiEnemyNoticeLimit.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actEnemyNoticeLimitList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyNoticeLimit::EnemyNoticeLimit(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool EnemyNoticeLimit::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

bool EnemyNoticeLimit::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool EnemyNoticeLimit::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool EnemyNoticeLimit::isChangeable() const {
    if (ksys::act::ai::Ai::isChangeable())
        return true;
    return getCurrentChild()->isChangeable();
}

// NON_MATCHING: codegen only. The compiler gives the local EnemyNoticeLimitEntry and the
// InlineParamPack the opposite stack slots from the original, which keeps the entry at the
// bottom of the frame and the pack above it; every value and operation is identical.
void EnemyNoticeLimit::enter_(ksys::act::ai::InlineParamPack* params) {
    if (hasEnemyTarget(getActor())) {
        uking::act::EnemyNoticeLimitEntry entry;
        entry.mLink.acquire(getActor(), false);

        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const sead::Vector3f* target_pos = getEnemyTargetPos(getActor());
        const f32 dx = actor_pos.x - target_pos->x;
        const f32 dy = actor_pos.y - target_pos->y;
        const f32 dz = actor_pos.z - target_pos->z;
        entry.mDistance = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);

        if (tryAddToEnemyNoticeLimitList(
                &uking::act::DamageInfoMgr::instance()->getEnemyNoticeLimitList(), entry,
                *mOverNum_s)) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
            changeChild("定員内", &pack);
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
            changeChild("定員オーバー", &pack);
        }
    } else {
        {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
            changeChild("定員オーバー", &pack);
        }
        setFailed();
    }
}

// NON_MATCHING: codegen only. Same stack slot swap of the local EnemyNoticeLimitEntry and the
// InlineParamPack as in enter_; the control flow and the computed values are identical.
void EnemyNoticeLimit::calc_() {
    auto* child = getCurrentChild();

    if (!child->isFinished() && !child->isFailed() && child->isChangeable()) {
        if (isCurrentChild("定員オーバー")) {
            if (hasEnemyTarget(getActor())) {
                uking::act::EnemyNoticeLimitEntry entry;
                entry.mLink.acquire(getActor(), false);

                const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
                const sead::Vector3f* target_pos = getEnemyTargetPos(getActor());
                const f32 dx = actor_pos.x - target_pos->x;
                const f32 dy = actor_pos.y - target_pos->y;
                const f32 dz = actor_pos.z - target_pos->z;
                entry.mDistance = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);

                if (tryAddToEnemyNoticeLimitList(
                        &uking::act::DamageInfoMgr::instance()->getEnemyNoticeLimitList(), entry,
                        *mOverNum_s)) {
                    ksys::act::ai::InlineParamPack pack;
                    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
                    changeChild("定員内", &pack);
                }
            } else {
                setFailed();
            }
        } else if (!isInEnemyNoticeLimitList(
                       &uking::act::DamageInfoMgr::instance()->getEnemyNoticeLimitList(),
                       getActor())) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
            changeChild("定員オーバー", &pack);
        }
    }

    child->setDynamicParam(*getEnemyTargetPos(getActor()), "TargetPos");
}

void EnemyNoticeLimit::leave_() {
    removeFromEnemyNoticeLimitList(
        &uking::act::DamageInfoMgr::instance()->getEnemyNoticeLimitList(), getActor());
}

void EnemyNoticeLimit::loadParams_() {
    getStaticParam(&mOverNum_s, "OverNum");
}

}  // namespace uking::ai
