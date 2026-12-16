#include "Game/Actor/Player/Action/actionPlayerHangWallCatch.h"

#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"

namespace uking::action {

PlayerHangWallCatch::PlayerHangWallCatch(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: only the instruction scheduling, the operand order of a commutative bitwise
// operation and the stack slot chosen for the yaw index differ; the logic is identical.
void PlayerHangWallCatch::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x40;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x2;

    // How far the player already climbed above the foot of the waterfall, clamped to the interval
    // the animation expects.
    f32 climb_ratio = static_cast<uking::act::Player*>(mActor)->mWallHitPos.y -
                      static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.y -
                      uking::act::cWaterFallClimbOffsetY;
    if (climb_ratio < 0.0f)
        climb_ratio = 0.0f;
    else if (climb_ratio > 0.5f)
        climb_ratio = 0.5f;
    static_cast<uking::act::Player*>(mActor)->getASList()->setObjectStateValue(0x10, 0,
                                                                               climb_ratio);

    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SwimHangClimb", true,
                                                                        -1.0f);

    // Face away from the wall the player is hanging on.
    const u32 yaw_idx = uking::act::cYawIdxMask &
                        (static_cast<uking::act::Player*>(mActor)->mTargetYawIdx ^ 0x80000000);
    static_cast<uking::act::Player*>(mActor)->setFacingYawIdx(&yaw_idx);
    static_cast<uking::act::Player*>(mActor)->mFacingYawIdx =
        uking::act::cYawIdxMask &
        (static_cast<uking::act::Player*>(mActor)->mTargetYawIdx ^ 0x80000000);

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->mWaterFallClimbSpeed.value = 0.0f;
    player->mWaterFallClimbSpeed.prev_value = 0.0f;

    if (auto* cc = mActor->getCharacterController())
        cc->setMotionType(ksys::act::MotionType::Hover);

    if (!static_cast<uking::act::Player*>(mActor)->isSwordEquipmentType())
        static_cast<uking::act::Player*>(mActor)->putAwayCurrentEquipment(false, false);
}

void PlayerHangWallCatch::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->setMotionType(ksys::act::MotionType::InAir);
}

// NON_MATCHING: the contact point iterator is kept in memory rather than promoted to registers,
// which changes the stack layout and the register allocation throughout the search loop. The logic
// is identical.
void PlayerHangWallCatch::calc_() {
    sead::Vector3f velocity = sead::Vector3f::zero;

    sead::Vector3f dir(static_cast<uking::act::Player*>(mActor)->mBasis(0, 2),
                       static_cast<uking::act::Player*>(mActor)->mBasis(1, 2),
                       static_cast<uking::act::Player*>(mActor)->mBasis(2, 2));
    dir.normalize();

    ksys::phys::SphereCast cast(
        ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::HitAll, nullptr, 0x80,
        ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero,
        uking::act::cPlayerCastRadius, sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

    auto* info = cast.getContactPointInfo();
    info->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
    info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);

    sead::Vector3f start = static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;
    start += dir * uking::act::cPlayerCastRadius;
    sead::Vector3f end = start;
    end.y += 1.35f;
    cast.setStartAndEnd(start, end);

    ksys::phys::ShapeCast& shape_cast = cast;
    shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes);

    bool found = false;
    if (cast.hasHit()) {
        for (auto it = info->begin(); it != info->end() && !found; ++it) {
            const auto* point = it.getPoint();
            auto* body = point->body_b;
            if (!body)
                continue;

            sead::Vector3f linear_velocity;
            body->getLinearVelocity(&linear_velocity);
            if (linear_velocity.x == 0.0f && linear_velocity.y == 0.0f && linear_velocity.z == 0.0f)
                continue;

            sead::Vector3f body_pos;
            body->getPosition(&body_pos);
            sead::Vector3f diff =
                body_pos - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;
            diff.normalize();

            if (body->getMotionType() != ksys::phys::MotionType::Keyframed)
                linear_velocity.y = 0.0f;

            if (!(dir.dot(diff) > 0.0f))
                continue;

            velocity = linear_velocity * (1.0f / 30.0f);
            found = true;
        }
    }

    static_cast<uking::act::Player*>(mActor)->applyAnimDrivenVelocityToCharController(velocity);
    checkASFinishedOrHoldEvent();
}

bool PlayerHangWallCatch::isChangeable() const {
    return false;
}

}  // namespace uking::action
