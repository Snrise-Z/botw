#include "Game/Actor/AI/aiMetalObjectFixed.h"

#include "Game/Actor/MagneComponent.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actImpulseBaseProcLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::ai {

MetalObjectFixed::MetalObjectFixed(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MetalObjectFixed::~MetalObjectFixed() = default;

bool MetalObjectFixed::init_(sead::Heap* heap) {
    mIsFirstEnter = true;
    return true;
}

void MetalObjectFixed::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mIsFirstEnter) {
        mIsFirstEnter = false;
        const bool is_fixed_place = *mIsFixedPlace_m;
        auto* actor = mActor;
        if (is_fixed_place) {
            ksys::act::disableAllAttClients(actor);
            if (auto* body = actor->getMainBody())
                body->changeMotionType(ksys::phys::MotionType::Keyframed);
            changeChild("固定中", nullptr);
            return;
        }
        ksys::act::enableAllAttClients(actor);
        changeChild("通常", nullptr);
        return;
    }

    const bool is_fixed_place = *mIsFixedPlace_m;
    auto* actor = mActor;
    if (is_fixed_place) {
        if (auto* physics = actor->getPhysics())
            physics->resetRigidBodyMotion();
    }
    ksys::act::enableAllAttClients(actor);
    changeChild("通常", nullptr);
}

void MetalObjectFixed::calc_() {
    if (!isCurrentChild("固定中"))
        return;

    if (!getCurrentChild()->isChangeable())
        return;

    auto* actor = mActor;
    auto* magne_component = actor->getMagneComponent();
    if (!((magne_component && magne_component->isMagneGrabbed()) ||
          uking::act::hasSensorAttackOfType(actor) ||
          (actor->getImpulseBaseProcLink() && actor->getImpulseBaseProcLink()->mImpulse > 0.0f))) {
        return;
    }

    // Re-read the actor: the calls above could have changed it.
    actor = mActor;
    if (*mIsFixedPlace_m) {
        if (auto* physics = actor->getPhysics())
            physics->resetRigidBodyMotion();
    }

    ksys::act::enableAllAttClients(actor);
    changeChild("通常", nullptr);
}

void MetalObjectFixed::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MetalObjectFixed::loadParams_() {
    getMapUnitParam(&mIsFixedPlace_m, "IsFixedPlace");
}

}  // namespace uking::ai
