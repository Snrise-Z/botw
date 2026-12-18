#include "Game/Actor/AI/aiEnemyPermitAttackSelect.h"

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

EnemyPermitAttackSelect::EnemyPermitAttackSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyPermitAttackSelect::~EnemyPermitAttackSelect() = default;

bool EnemyPermitAttackSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool EnemyPermitAttackSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool EnemyPermitAttackSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the test of the timer comparison result uses a boolean test of the whole value
// instead of a single-bit test; the comparison result is already 0 or 1, so both are equivalent.
void EnemyPermitAttackSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    bool is_permitted = false;

    if (const auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const bool is_ignored = *mIsIgnoreEnemyMgr_s;
        const bool can_attack = enemy->mGlobalNoAtkTimer.value <= sead::Mathf::epsilon();
        if (is_ignored || !can_attack)
            is_permitted = is_ignored && can_attack;
        else
            is_permitted = uking::act::isEnemyAttackPermitIntervalOver(
                &uking::act::DamageInfoMgr::instance()->getEnemyNoticeLimitList(), mActor);
    } else {
        is_permitted = uking::act::isEnemyAttackPermitIntervalOver(
            &uking::act::DamageInfoMgr::instance()->getEnemyNoticeLimitList(), mActor);
    }

    if (is_permitted)
        changeChild("攻撃許可", params);
    else
        changeChild("攻撃禁止", params);
}

// NON_MATCHING: the test of the timer comparison result uses a boolean test of the whole value
// instead of a single-bit test; the comparison result is already 0 or 1, so both are equivalent.
void EnemyPermitAttackSelect::calc_() {
    const auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;

    bool is_permitted = false;

    if (const auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const bool is_ignored = *mIsIgnoreEnemyMgr_s;
        const bool can_attack = enemy->mGlobalNoAtkTimer.value <= sead::Mathf::epsilon();
        if (is_ignored || !can_attack)
            is_permitted = is_ignored && can_attack;
        else
            is_permitted = uking::act::isEnemyAttackPermitIntervalOver(
                &uking::act::DamageInfoMgr::instance()->getEnemyNoticeLimitList(), mActor);
    } else {
        is_permitted = uking::act::isEnemyAttackPermitIntervalOver(
            &uking::act::DamageInfoMgr::instance()->getEnemyNoticeLimitList(), mActor);
    }

    if (is_permitted) {
        if (isCurrentChild("攻撃許可"))
            return;
        changeChild("攻撃許可", nullptr);
    } else {
        if (isCurrentChild("攻撃禁止"))
            return;
        changeChild("攻撃禁止", nullptr);
    }
}

void EnemyPermitAttackSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyPermitAttackSelect::loadParams_() {
    getStaticParam(&mIsIgnoreEnemyMgr_s, "IsIgnoreEnemyMgr");
}

}  // namespace uking::ai
