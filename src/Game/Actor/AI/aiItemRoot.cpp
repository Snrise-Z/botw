#include "Game/Actor/AI/aiItemRoot.h"

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/MagneComponent.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

ItemRoot::ItemRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ItemRoot::~ItemRoot() = default;

bool ItemRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ItemRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();
    auto* body = actor->getMainBody();

    if (!actor->getMapObject() || actor->hasPlacementLinkWithTypeFreeze()) {
        if (auto* model = actor->getModel())
            ksys::gfx::UkingModelRenderOptionsMgr::instance()->setWindVtxTransformLieIntensity(
                model);
    } else if (body && *mInitMotionStatus_m == 0) {
        body->changeMotionType(ksys::phys::MotionType::Fixed);
    }

    if (body && actor->getConstraints().hasConstraints()) {
        body->changeMotionType(ksys::phys::MotionType::Dynamic);
        if (ksys::act::hasTag(actor, ksys::act::tags::HeartContainer) ||
            ksys::act::hasTag(actor, ksys::act::tags::StaminaContainer)) {
            body->enableContactLayer(ksys::phys::ContactLayer::EntityGround);
            body->enableContactLayer(ksys::phys::ContactLayer::EntityGroundRough);
        }
    }

    mIsHit = false;
    changeToInitialState();
}

// NON_MATCHING: the contact layer read is kept in a register instead of being spilled to the
// stack and reloaded; the comparison and the behaviour are identical.
void ItemRoot::calc_() {
    auto* actor = getActor();

    auto* magne = actor->getMagneComponent();
    const bool is_magne_grabbed = magne && magne->isMagneGrabbed();
    const bool has_sensor_attack = uking::act::hasSensorAttackOfType(actor);
    if (is_magne_grabbed || has_sensor_attack || actor->checkBasicSig())
        mIsHit = true;

    auto* body = actor->getMainBody();
    if (!body)
        return;

    if (body->getMotionType() == ksys::phys::MotionType::Dynamic)
        return;

    if (!mIsHit)
        return;

    const auto contact_layer = body->getContactLayer();
    if (contact_layer == ksys::phys::ContactLayer::EntityNoHit)
        return;

    body->changeMotionType(ksys::phys::MotionType::Dynamic);

    auto* info = uking::act::getSensorAttackInfo(actor, 0);
    if (!info)
        return;

    if (auto* map_obj = actor->getMapObject()) {
        actor->setDeleteDistance(ksys::map::PlacementMgr::instance()->getDeleteDistance(map_obj));
        map_obj->setRevivalFlagValueIf(ksys::map::ActorData::Flag::RevivalEnable, true);
    }

    actor->emitBasicSigOn();

    if (!sead::IsDerivedFrom<uking::act::DynamicActor>(actor))
        return;

    const f32 rate = *mAtHitImpulseRate_s;
    const sead::Vector3f impulse = info->mAttackVelocity * rate;
    uking::act::applyAttackImpulse(actor, impulse, info, info);
}

void ItemRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ItemRoot::loadParams_() {
    getStaticParam(&mAtHitImpulseRate_s, "AtHitImpulseRate");
    getMapUnitParam(&mInitMotionStatus_m, "InitMotionStatus");
}

void ItemRoot::changeToInitialState() {
    changeToNormal();
}

void ItemRoot::changeToNormal() {
    changeChild("通常", nullptr);
}

}  // namespace uking::ai
