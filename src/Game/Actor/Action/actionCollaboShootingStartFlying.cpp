#include "Game/Actor/Action/actionCollaboShootingStartFlying.h"
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Camera/ProjLookAtCamera.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldShootingStar.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

namespace {

/// Returns whether @a pos is inside one of the areas the shooting star must not land in.
bool isInRestrictedArea(const sead::Vector3f& pos) {
    const auto is_near = [&pos](f32 x, f32 z, f32 radius) {
        const f32 dx = x - pos.x;
        const f32 dz = z - pos.z;
        return sead::Mathf::sqrt(dx * dx + dz * dz) < radius;
    };

    return is_near(320.0f, -3125.0f, 210.0f) || is_near(312.0f, -2197.0f, 700.0f) ||
           is_near(-3625.0f, -1865.0f, 150.0f) || is_near(2435.0f, -2570.0f, 90.0f) ||
           is_near(-2110.145f, 2616.955f, 130.0f) || is_near(2970.184f, 235.4673f, 135.0f);
}

}  // namespace

CollaboShootingStartFlying::CollaboShootingStartFlying(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

CollaboShootingStartFlying::~CollaboShootingStartFlying() = default;

bool CollaboShootingStartFlying::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void CollaboShootingStartFlying::enter_(ksys::act::ai::InlineParamPack* params) {
    mOnScreenTime = 0.0f;
    mTotalTime = 0.0f;
    mZeroVelocityTime = 0.0f;

    const f32 velocity_min = *mInitialVelocityMin_s;
    const f32 velocity_max = *mInitialVelocityMax_s;
    mInitialVelocity =
        sead::GlobalRandom::instance()->getF32Range(velocity_min, velocity_max) * 30.0f;

    if (auto* star = ksys::world::findShootingStar(mShootingStarKey)) {
        if (auto* body = mActor->getMainBody()) {
            sead::Vector3f dir = star->mTranslate - mActor->getMtx().getTranslation();
            dir.normalize();
            body->setLinearVelocity(dir * mInitialVelocity);
        }
    }

    mActor->getMainBody()->setGravityFactor(0.0f);
}

void CollaboShootingStartFlying::leave_() {
    ksys::act::ai::Action::leave_();
}

void CollaboShootingStartFlying::loadParams_() {
    getStaticParam(&mInitialVelocityMax_s, "InitialVelocityMax");
    getStaticParam(&mInitialVelocityMin_s, "InitialVelocityMin");
    getStaticParam(&mLookSuccessRate_s, "LookSuccessRate");
    getAITreeVariable(&mCollaboShootingStarId_a, "CollaboShootingStarId");
    mShootingStarKey.setKey(mCollaboShootingStarId_a->cstr());
}

bool CollaboShootingStartFlying::isActorOnScreen() {
    auto* camera = ksys::CameraMgr::instance()->getLookAtCamera();
    if (!camera)
        return false;

    sead::Vector3f look;
    camera->getLookVectorByMatrix(&look);

    const bool is_in_front =
        (mActor->getMtx().getTranslation() - camera->getPos()).dot(look) < 0.0f;
    if (!is_in_front)
        return false;

    auto* viewport = ksys::CameraMgr::instance()->getViewport();
    if (!viewport)
        return false;

    sead::PerspectiveProjection projection;
    cam::setupProjectionFromCamera(static_cast<ksys::ProjLookAtCamera*>(camera), &projection);

    sead::Vector2f screen_pos;
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    camera->projectByMatrix(&screen_pos, pos, projection, *viewport);

    screen_pos.x /= viewport->getSizeX();
    screen_pos.y /= viewport->getSizeY();
    if (screen_pos.x > -0.5f && screen_pos.x < 0.5f)
        return screen_pos.y > -0.5f && screen_pos.y < 0.5f;
    return false;
}

// NON_MATCHING: codegen only. The address of mZeroVelocityTime that is passed to
// ksys::Timer::update is reused for the timeout comparison instead of being recomputed, which
// makes the function two instructions longer; everything else is identical.
void CollaboShootingStartFlying::calc_() {
    if (isFinished() || isFailed())
        return;

    if (isActorOnScreen())
        ksys::Timer::update(&mOnScreenTime, 1.0f);
    ksys::Timer::update(&mTotalTime, 1.0f);

    const sead::Vector3f& actor_velocity = mActor->getVelocity();
    sead::Vector3f velocity;
    if (actor_velocity.x == 0.0f && actor_velocity.y == 0.0f && actor_velocity.z == 0.0f) {
        velocity = -sead::Vector3f::ey;
        ksys::Timer::update(&mZeroVelocityTime, 1.0f);
    } else {
        velocity = actor_velocity;
    }

    if (mZeroVelocityTime > 60.0f)
        setFailed();

    bool emit_tail = true;
    if (velocity.y <= 0.0f) {
        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        query.enableLayer(ksys::phys::ContactLayer::EntityGround);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
        query.enableLayer(ksys::phys::ContactLayer::EntityHitOnlyGround);
        query.enableLayer(ksys::phys::ContactLayer::EntityWater);

        sead::Vector3f dir;
        dir = velocity;
        const f32 dir_len = dir.normalize();

        sead::Vector3f pos = mActor->getMtx().getTranslation();
        query.setStartAndDisplacementScaled(
            pos, dir, dir_len * ksys::VFR::instance()->getDeltaFrame() + 1.0f);

        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
            query.getHitPosition(&pos);

            f32 terrain_height = -1.0f;
            f32 water_height = -1.0f;
            const bool has_terrain = uking::act::getTerrainHeight(&terrain_height, pos);
            const bool has_water = uking::act::getWaterHeight(&water_height, pos);
            f32 height_diff = -1.0f;
            if (has_terrain && has_water)
                height_diff = water_height - terrain_height;

            auto* star = ksys::world::findShootingStar(mShootingStarKey);
            if (!star)
                return;

            const f32 dx = star->mTranslate.x - pos.x;
            const f32 dz = star->mTranslate.z - pos.z;

            if (height_diff > 0.0f || ksys::world::Manager::instance() == nullptr) {
                setFailed();
            } else if (ksys::world::Manager::instance()->getStageType() ==
                           ksys::StageType::OpenWorld &&
                       isInRestrictedArea(pos)) {
                setFailed();
            } else if (dx * dx + dz * dz > ksys::world::getShootingStarImpactRadius() *
                                               ksys::world::getShootingStarImpactRadius()) {
                setFailed();
            } else {
                mActor->getEventBlocked() = true;
                if (mOnScreenTime / mTotalTime * 100.0f > *mLookSuccessRate_s) {
                    star->setFalloutFlag(true);
                    setFinished();
                } else {
                    setFailed();
                }
                emit_tail = false;
            }
        }
    }

    if (emit_tail) {
        ksys::xlink::flyingObjectEmitXlink(mActor, "Tail", ksys::xlink::SearchType::Both,
                                           &mTailEffect);
    }

    if (auto* star = ksys::world::findShootingStar(mShootingStarKey)) {
        if (auto* body = mActor->getMainBody()) {
            sead::Vector3f dir = star->mTranslate - mActor->getMtx().getTranslation();
            dir.normalize();
            body->setLinearVelocity(dir * mInitialVelocity);
        }
    }
}

}  // namespace uking::action
