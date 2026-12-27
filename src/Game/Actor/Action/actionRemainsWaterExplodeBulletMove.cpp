#include "Game/Actor/Action/actionRemainsWaterExplodeBulletMove.h"

#include "Game/Actor/Action/actionRemainsWaterChaseBulletMove.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

RemainsWaterExplodeBulletMove::RemainsWaterExplodeBulletMove(const InitArg& arg)
    : RemainsWaterBulletAction(arg) {}

RemainsWaterExplodeBulletMove::~RemainsWaterExplodeBulletMove() = default;

bool RemainsWaterExplodeBulletMove::init_(sead::Heap* heap) {
    return RemainsWaterBulletAction::init_(heap);
}

void RemainsWaterExplodeBulletMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mInWaterEffectStarted = false;
    mChaseRotSpdMultiplier = 1.0f;
    mMaxSpeedMultiplier = 1.0f;
    RemainsWaterBulletAction::enter_(params);
}

void RemainsWaterExplodeBulletMove::leave_() {
    RemainsWaterBulletAction::leave_();
    if (mInWaterEffect.isValid())
        mInWaterEffect.fadeXLink();
}

void RemainsWaterExplodeBulletMove::loadParams_() {
    RemainsWaterBulletAction::loadParams_();
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mCloseRadius_s, "CloseRadius");
    getStaticParam(&mChaseAngleMulRate_s, "ChaseAngleMulRate");
    getStaticParam(&mFarRadius_s, "FarRadius");
    getStaticParam(&mChaseRotSpdRate_s, "ChaseRotSpdRate");
    getStaticParam(&mChaseSpdRate_s, "ChaseSpdRate");
    getMapUnitParam(&mRemainsWaterBulletAngle_m, "RemainsWaterBulletAngle");
    getMapUnitParam(&mRemainsWaterBulletOffset_m, "RemainsWaterBulletOffset");
}

void RemainsWaterExplodeBulletMove::calc_() {
    updateChaseMultipliers();
    RemainsWaterBulletAction::calc_();
}

// NON_MATCHING: The interpolation inputs use different registers, and the compiler shares
// the exit test after a NaN or a successful matrix update. The extra zero argument never
// read by makeMtxFromForwardAndUp is omitted.
void RemainsWaterExplodeBulletMove::updateChaseVelocity() {
    auto* actor = mActor;
    if (actor->getInWater()) {
        auto* body = actor->getMainBody();
        if (!body || !body->isAddedToWorld())
            return;

        sead::Vector3f pos, target, velocity;
        calcTargetPosAroundPlayer(&target);
        body->getPosition(&pos);
        body->getLinearVelocity(&velocity);
        if (velocity.isNan())
            return;

        // Chase in the horizontal plane, preserving the body's vertical velocity.
        const f32 vertical_speed = velocity.y;
        velocity *= 1.0f / 30.0f;
        velocity.y = 0.0f;
        sead::Vector3f delta = target - pos;
        delta.y = 0.0f;

        f32 max_speed = *mMaxSpeed_s;
        if (sead::Vector2f{velocity.x, velocity.z}.length() > 0.0f && delta.length() > 0.0f) {
            sead::Vector3f axis;
            f32 angle;
            ksys::util::calcRotationAxisAndAngle(&axis, &angle, delta, velocity,
                                                 sead::Vector3f::ey);
            angle = sead::Mathf::abs(sead::Mathf::rad2deg(angle));
            max_speed *= 1.0 - 0.02 * sead::Mathf::clamp(angle, 0.0f, 15.0f);
        }

        sead::Vector3f dir;
        if (sead::Vector2f{velocity.x, velocity.z}.length() > 0.0f) {
            auto target_dir = delta;
            target_dir.normalize();
            dir.set(velocity);
            dir.normalize();
            lerpVec3FrameRateIndependent(&dir, &target_dir,
                                         *mChaseRotSpdRate_s * mChaseRotSpdMultiplier);
            dir.normalize();
        } else {
            dir.set(delta);
            dir.normalize();
        }

        const f32 speed = sead::Mathf::clampMax(delta.length(), max_speed * mMaxSpeedMultiplier);
        const auto target_velocity = dir * speed;
        const auto current_velocity = velocity;
        velocity = ksys::util::lerp(current_velocity, target_velocity,
                                    ksys::VFR::getLerpFactor(*mChaseSpdRate_s));

        // Cap the displacement at the distance left to the target for this frame.
        const f32 distance = sead::Mathf::sqrt(ksys::util::sqXZDistance(target, pos));
        if (ksys::VFR::instance()->getDeltaFrame() > 0.0f) {
            const f32 limit = distance / ksys::VFR::instance()->getDeltaFrame();
            if (velocity.squaredLength() > limit * limit) {
                const f32 length = velocity.length();
                if (length > 0.0f)
                    velocity *= limit / length;
            }
        }
        velocity = velocity * 30.0f;
        velocity.y = vertical_speed;
        body->setLinearVelocity(velocity);

        if (!mInWaterEffectStarted) {
            ksys::xlink::xlinkSearchAndEmit(actor, "InWater", ksys::xlink::SearchType::Both,
                                            &mInWaterEffect);
            mInWaterEffectStarted = true;
        }
        if (sead::Vector2f{velocity.x, velocity.z}.length() > 0.0f) {
            sead::Matrix34f mtx;
            auto forward = velocity;
            forward.y = 0.0f;
            forward.normalize();
            ksys::util::makeMtxFromForwardAndUp(&mtx, forward, sead::Vector3f::ey, pos);
            mInWaterEffect.setMtx(mtx);
            return;
        }
    }

    if (mInWaterEffect.isValid()) {
        mInWaterEffect.fadeXLink();
        mInWaterEffectStarted = false;
    }
}

// NON_MATCHING: The compiler interleaves the rows of the rotation product and the three
// coordinate calculations differently. It omits the extra zero argument that
// makeMtxFromForwardAndUp never reads.
void RemainsWaterExplodeBulletMove::calcTargetPosAroundPlayer(sead::Vector3f* pos) {
    if (!pos)
        return;

    const auto bullet_pos = mActor->getMtx().getTranslation();
    pos->set(bullet_pos);
    ksys::act::ActorLinkConstDataAccess player;
    if (!act::PlayerInfo::getPlayerMaybe(&player))
        return;

    const auto& player_mtx = player.getActorMtx();
    sead::Vector3f player_pos;
    player_mtx.getTranslation(player_pos);
    if (!act::PlayerBase::isZoraRiding(player)) {
        pos->set(player_pos);
        return;
    }

    auto backward = -sead::Vector3f::ez;
    backward.rotate(player_mtx);
    sead::Matrix34f mtx;
    ksys::util::makeMtxFromForwardAndUp(&mtx, backward, sead::Vector3f::ey, player_pos);
    sead::Matrix33f rot;
    rot.makeR({0.0f, *mRemainsWaterBulletAngle_m * *mChaseAngleMulRate_s, 0.0f});
    sead::Matrix34CalcCommon<f32>::multiply(mtx, mtx, rot);

    const f32 close_radius = *mCloseRadius_s;
    const f32 rate = calcRemainingASRate();
    const f32 radius = close_radius + rate * (*mFarRadius_s - *mCloseRadius_s);
    const auto target = mtx * sead::Vector3f{0.0f, 0.0f, radius};
    pos->set((bullet_pos + target) * 0.5f);
}

}  // namespace uking::action
