#include "Game/Actor/Action/actionDemoSweep.h"
#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Area/actAreaActor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyFromShape.h"
#include "KingSystem/Physics/System/physEntityGroupFilter.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

DemoSweep::DemoSweep(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoSweep::~DemoSweep() = default;

bool DemoSweep::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DemoSweep::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* area_actor = sead::DynamicCast<uking::act::AreaActor>(getActor());
    if (!area_actor)
        return;

    auto* body = area_actor->mRigidBody;
    if (!body)
        return;

    u32 mask = ksys::phys::orEntityGroundHitMask(0, ksys::phys::GroundHit::Camera);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::CameraBody);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Player);
    body->setGroundHitMask(ksys::phys::ContactLayer::EntityGround, mask);
}

void DemoSweep::leave_() {
    ksys::act::ai::Action::leave_();
}

void DemoSweep::loadParams_() {
    getDynamicParam(&mDynScalingTime_d, "DynScalingTime");
}

// NON_MATCHING: the compiler emits a compare-against-zero branch instead of a single-bit test for
// the branch on the chase() result. The condition and all other code are identical.
void DemoSweep::calc_() {
    auto* actor = getActor();
    const f32 target_radius = actor->getScale().x;

    auto* area_actor = sead::DynamicCast<uking::act::AreaActor>(actor);
    if (!area_actor)
        return;

    auto* body = area_actor->mRigidBody;
    if (!body)
        return;

    if (!sead::IsDerivedFrom<ksys::phys::RigidBodyFromShape>(body))
        return;

    auto* capsule = static_cast<ksys::phys::CapsuleRigidBody*>(body);
    f32 radius = capsule->getRadius();
    const f32 step = *mDynScalingTime_d > 0.0f ? target_radius / *mDynScalingTime_d : 1.0f;

    const bool reached = sead::Mathf::chase(&radius, target_radius, step);
    capsule->setRadius(radius);
    if (reached)
        setFinished();
}

}  // namespace uking::action
