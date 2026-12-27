#include "Game/Actor/Player/Action/actionPlayerWaterDivingJump.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actYawIdx.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerWaterDivingJump::PlayerWaterDivingJump(const InitArg& arg) : PlayerAction(arg) {}

bool PlayerWaterDivingJump::isFinished() const {
    return static_cast<uking::act::Player*>(mActor)->isSurfingOnGround();
}

bool PlayerWaterDivingJump::isChangeable() const {
    return true;
}

// NON_MATCHING: the inlined fixed-point rotation-matrix builder is scheduled and register-allocated
// differently; the generated arithmetic and stores are equivalent.
void PlayerWaterDivingJump::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 2;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x2000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x20000;

    act::makeYawMatrix(static_cast<act::Player*>(mActor)->mYawMtx,
                       static_cast<act::Player*>(mActor)->mFacingYawIdx);
    act::makeYawMatrix(static_cast<act::Player*>(mActor)->mBasisRot, 0);

    if (static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) != "Jump") {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = *mDiveSpeedF_s;
        player->mWaterFallClimbSpeed.prev_value = *mDiveSpeedF_s;
        if (auto* cc = mActor->getCharacterController()) {
            cc->setJumping(true);
            cc->setJumpHeight(*mDiveHeight_s);
        }
    }

    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("WaterDiveJump", true,
                                                                        -1.0f);
    static_cast<uking::act::Player*>(mActor)->putAwayCurrentEquipment(false, false);

    if (auto* cc = mActor->getCharacterController()) {
        static_cast<uking::act::Player*>(mActor)->mSavedMaxImpulse = cc->getMaxImpulse();
        cc->setMaxImpulse(10000000.0f);
    }
}

void PlayerWaterDivingJump::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->setMaxImpulse(static_cast<uking::act::Player*>(mActor)->mSavedMaxImpulse);
}

void PlayerWaterDivingJump::loadParams_() {
    getStaticParam(&mDiveSpeedF_s, "DiveSpeedF");
    getStaticParam(&mDiveHeight_s, "DiveHeight");
    getStaticParam(&mDiveSpeedDec_s, "DiveSpeedDec");
}

// NON_MATCHING: the 3x3-by-3x3 basis multiplication is scheduled and register-allocated
// differently, which also changes how the zero translation column is assembled; the arithmetic is
// equivalent.
void PlayerWaterDivingJump::calc_() {
    static_cast<uking::act::Player*>(mActor)->getASList()->setBone(
        static_cast<uking::act::Player*>(mActor)->mBoneAccessKeys[0]);

    static_cast<uking::act::Player*>(mActor)->mBasis.setMul(
        static_cast<uking::act::Player*>(mActor)->mYawMtx,
        sead::Matrix34f(static_cast<uking::act::Player*>(mActor)->mBasisRot));

    if (static_cast<uking::act::Player*>(mActor)->getVelocity().y < 0.0f) {
        const f32 zero = 0.0f;
        static_cast<uking::act::Player*>(mActor)->mWaterFallClimbSpeed.chase(zero,
                                                                             *mDiveSpeedDec_s);
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

}  // namespace uking::action
