#include "Game/Actor/Player/Action/actionPlayerWaterDivingJump.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

namespace {

/// Builds the same rotation matrix as sead::Matrix33f::makeRIdx. makeRIdx cannot be instantiated
/// with this toolchain because it default-initialises const sine/cosine arrays, so the rotation is
/// built from the fixed-point angle table directly.
__attribute__((always_inline)) inline void makeRotationIdx(sead::Matrix33f& m, u32 xr, u32 yr,
                                                           u32 zr) {
    f32 sin_x, cos_x;
    f32 sin_y, cos_y;
    f32 sin_z, cos_z;
    sead::Mathf::sinCosIdx(&sin_x, &cos_x, xr);
    sead::Mathf::sinCosIdx(&sin_y, &cos_y, yr);
    sead::Mathf::sinCosIdx(&sin_z, &cos_z, zr);

    m.m[0][0] = cos_y * cos_z;
    m.m[1][0] = cos_y * sin_z;
    m.m[2][0] = -sin_y;

    m.m[0][1] = sin_x * sin_y * cos_z - cos_x * sin_z;
    m.m[1][1] = sin_x * sin_y * sin_z + cos_x * cos_z;
    m.m[2][1] = sin_x * cos_y;

    m.m[0][2] = cos_x * cos_z * sin_y + sin_x * sin_z;
    m.m[1][2] = cos_x * sin_z * sin_y - sin_x * cos_z;
    m.m[2][2] = cos_x * cos_y;
}

}  // namespace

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

    makeRotationIdx(static_cast<uking::act::Player*>(mActor)->mYawMtx, 0,
                    static_cast<uking::act::Player*>(mActor)->mFacingYawIdx, 0);
    makeRotationIdx(static_cast<uking::act::Player*>(mActor)->mBasisRot, 0, 0, 0);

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
