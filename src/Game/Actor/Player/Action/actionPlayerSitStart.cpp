#include "Game/Actor/Player/Action/actionPlayerSitStart.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSitStart::PlayerSitStart(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: Player::getFacingYawIdx hands its result back through a hidden return slot in the
// original while the declaration used here returns a plain s32; the rest is register allocation.
void PlayerSitStart::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SitDownSt", true, -1.0f);

    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;

    controller->setGravityFactor(0.0f);

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::Attention::instance()->getAttentionTargetActor(&accessor)) {
        const sead::Matrix34f& mtx = accessor.getActorMtx();

        sead::Vector3f front_dir = {mtx(0, 2), mtx(1, 2), mtx(2, 2)};
        front_dir.normalize();

        const sead::Vector3f pos = mtx.getTranslation() + front_dir;
        warpActorToPosition(controller, pos);

        static_cast<uking::act::Player*>(mActor)->mFacingYawIdx =
            sead::MathCalcCommon<f32>::atan2Idx(-front_dir.x, -front_dir.z);

        auto* player = static_cast<uking::act::Player*>(mActor);
        const u32 yaw = (player->mFacingYawIdx ^ 0x80000000) & uking::act::cYawIdxMask;
        const s32 facing = player->getFacingYawIdx();
        const s32 delta = (yaw - facing) & uking::act::cYawIdxMask;
        player->rotateYawMtxByYaw(&delta);
    }
}

void PlayerSitStart::calc_() {
    static_cast<uking::act::Player*>(mActor)->applyAnimDrivenVelocityToCharController(
        sead::Vector3f::zero);

    if (mActor->getASList()->isASFinished(0, 0))
        setFinished();
}

void PlayerSitStart::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setGravityFactor(1.0f);
}

bool PlayerSitStart::isChangeable() const {
    return false;
}

}  // namespace uking::action
