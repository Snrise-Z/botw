#include "Game/Actor/AI/aiTargetAttackAttitudeTgt.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

static constexpr f32 cAttitudeChangeTime = 10.0f;
static constexpr u32 cAntiAttackFlag = 0x80;

TargetAttackAttitudeTgt::TargetAttackAttitudeTgt(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetAttackAttitudeTgt::~TargetAttackAttitudeTgt() = default;

void TargetAttackAttitudeTgt::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(cAttitudeChangeTime);
    changeToNormal(params);
}

void TargetAttackAttitudeTgt::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (getCurrentChild()->isFinished())
            setFinished();
        else
            setFailed();
    }

    if (!getCurrentChild()->isChangeable())
        return;

    if (isCurrentChild("通常")) {
        if (!isPlayerAimingAtActor()) {
            mTimer.reset(cAttitudeChangeTime);
            return;
        }
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon()) {
            mTimer.reset(cAttitudeChangeTime);
            changeToAntiAttack(nullptr);
        }
    } else if (isCurrentChild("対攻撃")) {
        if (isPlayerAimingAtActor()) {
            mTimer.reset(cAttitudeChangeTime);
            return;
        }
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon()) {
            mTimer.reset(cAttitudeChangeTime);
            changeToNormal(nullptr);
        }
    }
}

void TargetAttackAttitudeTgt::leave_() {
    setEnemyAntiAttackFlagMaybe(false);
}

void TargetAttackAttitudeTgt::setEnemyAntiAttackFlagMaybe(bool is_anti_attack) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor()))
        enemy->mInterestTargetFlags.change(cAntiAttackFlag, is_anti_attack);
}

void TargetAttackAttitudeTgt::loadParams_() {}

void TargetAttackAttitudeTgt::changeToNormal(ksys::act::ai::InlineParamPack* params) {
    setEnemyAntiAttackFlagMaybe(false);
    changeChild("通常", params);
}

void TargetAttackAttitudeTgt::changeToAntiAttack(ksys::act::ai::InlineParamPack* params) {
    setEnemyAntiAttackFlagMaybe(true);
    changeChild("対攻撃", params);
}

bool TargetAttackAttitudeTgt::isPlayerAimingAtActor() const {
    auto* actor = getActor();
    auto* target = actor ? getEnemyTargetLink(actor) : nullptr;
    if (target && ksys::act::isPlayerProfile(target)) {
        ksys::act::ActorLinkConstDataAccess player;
        uking::act::PlayerInfo::getPlayerMaybe(&player);
        if (uking::act::PlayerBase::isBowEquipmentTypeMaybe(player) ||
            uking::act::PlayerBase::isAiming(player)) {
            auto to_player =
                player.getActorMtx().getTranslation() - actor->getMtx().getTranslation();
            to_player.y = 0.0f;
            to_player.normalize();
            return to_player.dot(player.getActorMtx().getBase(2)) < -0.70710677f;
        }
    }
    return false;
}

}  // namespace uking::ai
