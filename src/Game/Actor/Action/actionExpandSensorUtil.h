#pragma once

#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action::expand_sensor {

inline ksys::phys::RigidBody* findAttackBody(ksys::act::Actor* actor) {
    return actor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), "AtkBody");
}

inline void setAttackParams(ksys::act::Actor* actor, s32 type, s32 attr) {
    const u32 attack_type = type == 0 ? 0x800 : type == 1 ? 1 : 0x1f01f;
    const u32 attack_attr = attr == 2 ? 76 : attr == 1 ? 74 : 73;
    auto* sensor = uking::act::getActorAttackSensor(actor);
    const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
    sensor->setAttackParams(0.0f, attack_type, attack_attr, attack->mPower.ref(),
                            attack->mImpulseLarge.ref(), attack->mGuardBreakPower.ref(), 0, -1,
                            false, 1, -1);
}

inline void ignite(ksys::act::Actor* actor) {
    auto* object = actor->getChemicalObject(0);
    if (object && object->getElementState() != 2)
        object->setElementState(0, 2, false, true, false);
}

inline void getPillarTransform(sead::Matrix34f* mtx, ksys::act::Actor* actor) {
    auto* body = actor->getMainBody();
    if (body && body->getMotionType() == ksys::phys::MotionType::Dynamic)
        body->getTransform(mtx);
    else
        actor->getHomeMtx(mtx);
}

inline sead::Vector3f getRayOrigin(const sead::Matrix34f& mtx) {
    sead::Vector3f offset{0.0f, -0.5f, 0.0f};
    offset.rotate(mtx);
    return mtx.getTranslation() + offset;
}

/// Offset both ray endpoints from the pillar origin, including the upper capsule cap.
inline void offsetRayEndpoints(sead::Vector3f* start, sead::Vector3f* end,
                               const sead::Matrix34f& mtx, sead::Vector3f vertex_a,
                               sead::Vector3f vertex_b, f32 radius) {
    vertex_b.y += radius;
    vertex_a.rotate(mtx);
    vertex_b.rotate(mtx);
    *end = vertex_b + *start;
    *start = vertex_a + *start;
}

}  // namespace uking::action::expand_sensor
