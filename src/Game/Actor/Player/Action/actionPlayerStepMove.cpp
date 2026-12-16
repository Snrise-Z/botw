#include "Game/Actor/Player/Action/actionPlayerStepMove.h"

#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"

namespace uking::action {

PlayerStepMove::PlayerStepMove(const InitArg& arg) : PlayerAction(arg) {}

void PlayerStepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x2;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x8000000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x4;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x200000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x800;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x8;

    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Stair", true, -1.0f);

    if (auto* cc = mActor->getCharacterController()) {
        cc->setMotionType(static_cast<u64>(ksys::act::MotionType::Hover));
        cc->setEnableStepUp(false);
    }
}

void PlayerStepMove::leave_() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->setMotionType(static_cast<u64>(ksys::act::MotionType::InAir));
        cc->setEnableStepUp(true);
    }
}

// NON_MATCHING: the contact point iterator is kept in memory rather than promoted to registers,
// which changes the stack layout and the register allocation throughout the search loop. The logic
// is identical.
void PlayerStepMove::calc_() {
    sead::Vector3f velocity = sead::Vector3f::zero;

    sead::Vector3f dir(static_cast<uking::act::Player*>(mActor)->mBasis(0, 2),
                       static_cast<uking::act::Player*>(mActor)->mBasis(1, 2),
                       static_cast<uking::act::Player*>(mActor)->mBasis(2, 2));
    dir.normalize();

    ksys::phys::SphereCast cast(ksys::phys::ContactLayer::EntityPlayer,
                                ksys::phys::GroundHit::HitAll, nullptr, 0x80,
                                ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero,
                                0.35f, sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

    auto* info = cast.getContactPointInfo();
    info->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
    info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);

    sead::Vector3f start = static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;
    start += dir * 0.35f;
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

bool PlayerStepMove::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
