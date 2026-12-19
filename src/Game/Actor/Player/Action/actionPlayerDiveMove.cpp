#include "Game/Actor/Player/Action/actionPlayerDiveMove.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::action {

PlayerDiveMove::PlayerDiveMove(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDiveMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x400;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x2000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x2000000;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SwimWait", true, -1.0f);

    if (auto* cc = mActor->getCharacterController())
        cc->mFlags2.set(0x20000 | 0x8);

    mPhase = Phase::Turn;
}

// NON_MATCHING: codegen only. The original folds the begin()/end() comparison before the contact
// point loop into an index-versus-point-count comparison and builds the loop's end iterator once,
// while this build constructs both iterators and rebuilds the end iterator on every iteration.
// As a consequence one more register is preserved across the loop.
void PlayerDiveMove::calc_() {
    if (mPhase == Phase::Turn) {
        {
            auto* player = static_cast<uking::act::Player*>(mActor);
            player->mWaterFallClimbSpeed.value = 0.0f;
            player->mWaterFallClimbSpeed.prev_value = 0.0f;
        }

        const sead::Vector3f& target = *mTargetPos_d;
        const f32 dx = target.x - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.x;
        const f32 dz = target.z - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.z;
        s32 yaw = sead::Mathf::atan2Idx(dx, dz);
        if (static_cast<uking::act::Player*>(mActor)->setYawMtx(&yaw, -1.0f, -1, 0x4000000)) {
            static_cast<uking::act::Player*>(mActor)->mAnimSpeedScale =
                sead::Mathf::sqrt(dx * dx + dz * dz) / *mAnmDrivenDist_s;
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SwimDash", true,
                                                                                -1.0f);
            mPhase = Phase::Dash;
        }
        static_cast<uking::act::Player*>(mActor)->actionCommon();
    } else if (mPhase == Phase::Dash) {
        static_cast<uking::act::Player*>(mActor)->applyAnimDrivenVelocityToMove();
        {
            auto* player = static_cast<uking::act::Player*>(mActor);
            const f32 speed = player->mWaterFallClimbSpeed.value * player->mAnimSpeedScale;
            player->mWaterFallClimbSpeed.value = speed;
            player->mWaterFallClimbSpeed.prev_value = speed;
        }
        static_cast<uking::act::Player*>(mActor)->actionCommon();

        const sead::Vector3f& target = *mTargetPos_d;
        const f32 dx = target.x - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.x;
        const f32 dz = target.z - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) <= *mFinishDist_s) {
            setFinished();
        } else if (mActor->getASList()->isASFinished(0, 0)) {
            setFailed();
        }
    }

    if (auto* cc = mActor->getCharacterController()) {
        if (auto* info = cc->getContactPointInfo()) {
            if (info->getNumContactPoints() != 0 && info->begin() != info->end()) {
                for (auto it = info->begin(); it != info->end(); ++it) {
                    const auto* body = (*it)->body_b;
                    if (!body)
                        continue;

                    if (body->getContactLayer() == ksys::phys::ContactLayer::EntityObject ||
                        body->getContactLayer() == ksys::phys::ContactLayer::EntityGroundObject ||
                        body->getContactLayer() == ksys::phys::ContactLayer::EntityTree)
                        setFailed();
                }
            }
        }
    }
}

void PlayerDiveMove::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->mFlags2.reset(0x20000 | 0x8);
}

void PlayerDiveMove::loadParams_() {
    getStaticParam(&mAnmDrivenDist_s, "AnmDrivenDist");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool PlayerDiveMove::isChangeable() const {
    return false;
}

}  // namespace uking::action
