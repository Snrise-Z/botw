#include "Game/Actor/AI/aiSunazarashiTowing.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::ai {

SunazarashiTowing::SunazarashiTowing(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SunazarashiTowing::~SunazarashiTowing() = default;

bool SunazarashiTowing::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SunazarashiTowing::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* cc = getActor()->getCharacterController()) {
        cc->setVelocityScale(0.0f);
        cc->setSpeedScale(1.0f);
    }

    changeChild("牽引開始", nullptr);
}

void SunazarashiTowing::calc_() {
    auto* child = getCurrentChild();
    if (isCurrentChild("牽引開始") && child->isFinished()) {
        changeToTowPlayerChild();
        return;
    }

    if (isCurrentChild("牽引開始") || isCurrentChild("牽引終了"))
        return;

    if (child->isFinished())
        changeChild("牽引終了", nullptr);
}

void SunazarashiTowing::changeToTowPlayerChild() {
    changeChild("プレイヤーを牽引", nullptr);

    auto* instance = getActor()->getPhysics();
    if (!instance)
        return;

    // While towing the player, the sunazarashi has to collide with the player's attack, with
    // objects, with indoor objects and with trees.
    instance->enableContactLayer(ksys::phys::ContactLayer::SensorAttackPlayer);
    instance->enableContactLayer(ksys::phys::ContactLayer::SensorObject);
    instance->enableContactLayer(ksys::phys::ContactLayer::SensorInDoor);
    instance->enableContactLayer(ksys::phys::ContactLayer::SensorTree);

    auto* body_group = instance->findBodyGroupByName("Tgt");
    if (!body_group)
        return;

    // The target used to bind the player must not be intersected by ray casts.
    auto& bodies = body_group->getRigidBodies();
    const s32 count = bodies.size();
    for (s32 i = 0; i < count; ++i) {
        if (auto* body = bodies[i])
            body->setExcludeFromRayCasts();
    }
}

void SunazarashiTowing::leave_() {
    auto* instance = getActor()->getPhysics();
    if (!instance)
        return;

    instance->disableAllContactLayers();

    auto* body_group = instance->findBodyGroupByName("Tgt");
    if (!body_group)
        return;

    auto& bodies = body_group->getRigidBodies();
    const s32 count = bodies.size();
    for (s32 i = 0; i < count; ++i) {
        if (auto* body = bodies[i])
            body->resetExcludeFromRayCasts();
    }
}

// NON_MATCHING: the compiler reserves the stack slots for the two SafeString temporaries at
// different offsets and with a different frame size; the calls and conditions are identical.
bool SunazarashiTowing::isChangeable() const {
    if (isCurrentChild("牽引開始"))
        return false;
    if (isCurrentChild("プレイヤーを牽引"))
        return false;

    auto* child = getCurrentChild();
    if (isCurrentChild("牽引終了"))
        return child->isFinished();

    return ksys::act::ai::Ai::isChangeable();
}

void SunazarashiTowing::loadParams_() {}

}  // namespace uking::ai
