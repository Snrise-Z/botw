#include "Game/Actor/AI/aiGanonBattleOnWallRoot.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actLastBoss.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

GanonBattleOnWallRoot::GanonBattleOnWallRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonBattleOnWallRoot::~GanonBattleOnWallRoot() = default;

bool GanonBattleOnWallRoot::init_(sead::Heap* heap) {
    mWallTimer.reset(900.0f);
    return true;
}

void GanonBattleOnWallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* controller = mActor->getCharacterController()) {
        mGravityDir = controller->mGravity;
        mGravityDir.normalize();
    }

    mDamageCount = 0;
    mRangedAttackCount = 0;
    const s32* life = mActor->getLife();
    mPreviousLife = life ? *life : 1;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("移動", &pack);
}

void GanonBattleOnWallRoot::updateByFireBallPartState() {
    if (auto* boss = sead::DynamicCast<act::LastBoss>(mActor)) {
        const sead::SafeString name("FireBall");
        if (ksys::act::getActorPartsActor(boss->getPartsActorList(), name).hasProcInCalcState()) {
            changeToStandby();
            return;
        }
    }
    changeToRangedAttack();
}

void GanonBattleOnWallRoot::changeToStandby() {
    sead::Vector3f target_pos;
    act::calcPosOffsetPerpToHomeDir(&target_pos, mActor);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("待機", &pack);
}

void GanonBattleOnWallRoot::changeToRangedAttack() {
    sead::Vector3f view_pos;
    act::calcPosOffsetPerpToHomeDir(&view_pos, mActor);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addVec3(view_pos, "ViewPos", -1);
    changeChild("遠距離攻撃", &pack);
    // Count the attempt even if the child name was not found.
    ++mRangedAttackCount;
}

void GanonBattleOnWallRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GanonBattleOnWallRoot::loadParams_() {
    getStaticParam(&mGuardianActivateHP_s, "GuardianActivateHP");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
