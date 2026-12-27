#include "Game/Actor/Player/AI/aiPlayerWaterFall.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

PlayerWaterFall::PlayerWaterFall(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PlayerWaterFall::~PlayerWaterFall() = default;

bool PlayerWaterFall::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the endStatus call is bound statically to PlayerDamageStatus::endStatus instead of
// dispatching through the vtable; the rest is register allocation and instruction scheduling.
void PlayerWaterFall::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* player = static_cast<uking::act::Player*>(mActor);

    player->mPlayerFlags2 &= ~0x01000000;
    player->putAwayCurrentEquipment(false, false);
    if (player->mDamageStatus.isStatusActive(2))
        player->mDamageStatus.endStatus(2);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::Attention::instance()->getAttentionTargetActor(&accessor);
    if (!accessor.hasProc()) {
        setFailed();
        return;
    }

    if (auto* map_object = accessor.getMapObject()) {
        if (auto* rails = static_cast<ksys::map::Rail**>(map_object->getRails_0())) {
            mRail = *rails;
            if (!mRail) {
                setFailed();
                return;
            }
        }
    }

    sead::Vector3f rail_end = mRail->calcTranslate(mRail->getNumPoints() - 1);
    player->mWaterFallTargetY = (rail_end.y - player->mWaterFallBasePos.y) + 20.0f;

    const sead::Matrix34f& mtx = accessor.getActorMtx();
    mTargetPos = mtx.getTranslation();
    mFrontDir = {mtx(0, 2), mtx(1, 2), mtx(2, 2)};
    mFrontDir.normalize();

    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(mTargetPos, "TargetPos", -1);

    if (auto* cc = mActor->getCharacterController()) {
        mSavedMotionType = cc->mMotionType;
        cc->mMotionType = 0;
        cc->mFlags2.resetBit(3);
    }

    if (handlePendingChildChange())
        return;

    if (player->isShieldRide_())
        changeChild("ゾーラ跳ね上げ", &child_params);
    else
        changeChild("潜水移動", &child_params);
}

// NON_MATCHING: only register allocation and instruction scheduling differ.
void PlayerWaterFall::calc_() {
    if (handlePendingChildChange())
        return;

    auto* player = static_cast<uking::act::Player*>(mActor);

    if (getCurrentChild()->isChangeable() && isCurrentChild("ゾーラ跳ね上げ")) {
        const f32 dx = player->mWaterFallBasePos.x - mTargetPos.x;
        const f32 dz = player->mWaterFallBasePos.z - mTargetPos.z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) <
            player->mWaterFallClimbSpeed.value * player->mWaterFallEndDistance) {
            ksys::act::ai::InlineParamPack child_params;
            child_params.addPointer(mRail, "RailPtr", ksys::AIDefParamType::Rail, -1);
            child_params.addVec3(mFrontDir, "FrontDir", -1);
            changeChild("登り", &child_params);
            return;
        }
    }

    ActionBase* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    if (isCurrentChild("潜水移動")) {
        ksys::act::ai::InlineParamPack child_params;
        child_params.addPointer(mRail, "RailPtr", ksys::AIDefParamType::Rail, -1);
        child_params.addVec3(mFrontDir, "FrontDir", -1);
        changeChild("登り", &child_params);
        return;
    }

    if (isCurrentChild("登り"))
        changeChild("ジャンプ", nullptr);
}

void PlayerWaterFall::leave_() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->mMotionType = mSavedMotionType;
        cc->mFlags2.setBit(3);
    }
}

void PlayerWaterFall::loadParams_() {}

bool PlayerWaterFall::isFinished() const {
    if (isCurrentChild("ジャンプ") && getCurrentChild()->isFinished())
        return true;

    return false;
}

// NON_MATCHING: only the layout of the conditional branches differs.
bool PlayerWaterFall::isFailed() const {
    if (getCurrentChild()->isFailed())
        return true;

    if (static_cast<const uking::act::Player*>(mActor)->mWaterFallActive)
        return false;

    if (isCurrentChild("潜水移動") || isCurrentChild("登り"))
        return true;

    return false;
}

bool PlayerWaterFall::isChangeable() const {
    return false;
}

}  // namespace uking::ai
