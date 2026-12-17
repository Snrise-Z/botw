#include "Game/Actor/Action/actionSiteBossGetUpLinear.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"

namespace uking::action {

namespace {
/// Flag on the site boss that is set while this action restores the boss's rigid bodies after the
/// ragdoll was put back on the ground.
constexpr s32 cRestoreRigidBodyFlag = 27;
}  // namespace

SiteBossGetUpLinear::SiteBossGetUpLinear(const InitArg& arg) : GetUpLinear(arg) {}

SiteBossGetUpLinear::~SiteBossGetUpLinear() = default;

bool SiteBossGetUpLinear::init_(sead::Heap* heap) {
    return GetUpLinear::init_(heap);
}

// NON_MATCHING: the contact point loop is set up differently by the compiler: the position query
// reuses the loop iterator in a single stack slot instead of materialising a second copy of the
// begin iterator, so the loop prologue is shorter and the frame is smaller. The cast, the loop and
// the resulting position are identical.
void SiteBossGetUpLinear::enter_(ksys::act::ai::InlineParamPack* params) {
    GetUpLinear::enter_(params);

    if (*mIsRestoreRigidBody_s) {
        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityHitOnlyGround, ksys::phys::GroundHit::HitAll, nullptr,
            0x80, ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero, 0.5f,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

        auto* info = cast.getContactPointInfo();
        info->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
        info->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
        info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);
        info->subscribeLayer(ksys::phys::ContactLayer::EntityAirWall);

        // The "Base" body of the ragdoll tells us where the boss ended up after falling over.
        if (auto* body = getActor()->findPhysicsBodyByName("Ragdoll", "Base")) {
            sead::Matrix34f mtx;
            body->getTransform(&mtx);

            sead::Vector3f warp_pos(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);

            // Cast a sphere down from above the body to find the ground the boss is lying on.
            const sead::Vector3f from(warp_pos.x, warp_pos.y + 2.5f, warp_pos.z);
            cast.setStartAndDisplacementScaled(from, -sead::Vector3f::ey, 5.5f);

            if (cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
                // Use the highest contact point so the boss is not warped into the ground.
                auto it = info->begin();
                const auto end = info->end();
                while (it != end) {
                    sead::Vector3f contact_pos =
                        it.getPointPosition(ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
                    if (contact_pos.y >= warp_pos.y)
                        warp_pos = contact_pos;
                    ++it;
                }
            }

            if (auto* cc = getActor()->getCharacterController()) {
                sead::Matrix34f warp_mtx;
                cc->getRigidBodyTransform(&warp_mtx);
                warp_mtx.m[0][3] = warp_pos.x;
                warp_mtx.m[1][3] = warp_pos.y;
                warp_mtx.m[2][3] = warp_pos.z;
                cc->setMtxForWarp(warp_mtx);
            }
        }
    }

    if (auto* boss = sead::DynamicCast<uking::act::SiteBoss>(getActor()))
        boss->mFlags.setBit(cRestoreRigidBodyFlag);
}

void SiteBossGetUpLinear::leave_() {
    GetUpLinear::leave_();

    if (auto* body = getActor()->getMainBody())
        body->setContactNone();

    if (auto* cc = getActor()->getCharacterController()) {
        cc->setContactNone();
        cc->setMotionType(ksys::act::MotionType::Hover);

        if (*mIsRestoreRigidBody_s) {
            if (auto* cc = getActor()->getCharacterController()) {
                if (auto* physics = getActor()->getPhysics()) {
                    auto* handler = physics->getAssignedSystemGroupHandler(0);
                    if (auto* body = cc->getRigidBody())
                        body->setContactLayerAndHandler(
                            ksys::phys::ContactLayer::EntityHitOnlyGround, handler);
                }
            }
        }
    }

    if (auto* boss = sead::DynamicCast<uking::act::SiteBoss>(getActor())) {
        boss->mFlags.resetBit(cRestoreRigidBodyFlag);
        boss->stopElectricShockEffect();
    }

    playAS("Wait_Battle", true, 2, 0, -1.0f);
}

void SiteBossGetUpLinear::loadParams_() {
    GetUpLinear::loadParams_();
    getStaticParam(&mIsRestoreRigidBody_s, "IsRestoreRigidBody");
    getStaticParam(&mForceRecoverOffset_s, "ForceRecoverOffset");
    getStaticParam(&mForceRecoverDist_s, "ForceRecoverDist");
}

void SiteBossGetUpLinear::calc_() {
    GetUpLinear::calc_();
}

}  // namespace uking::action
