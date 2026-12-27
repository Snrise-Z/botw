#include "Game/Actor/AI/aiBokoblinArrowAttack.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::ai {

BokoblinArrowAttack::BokoblinArrowAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void BokoblinArrowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void BokoblinArrowAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBackWalkStartDist_s, "BackWalkStartDist");
    getStaticParam(&mBackWalkEndDist_s, "BackWalkEndDist");
    getStaticParam(&mCliffCheckDist_s, "CliffCheckDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool BokoblinArrowAttack::isArrowPathBlocked() const {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return false;

    const s32 slot = *mWeaponIdx_s;
    auto* weapon = sead::DynamicCast<act::Weapon>(enemy->getWeapons()->getEquippedWeapon(slot));
    if (!weapon)
        return false;

    sead::Vector3f pos;
    weapon->getMtx().getTranslation(pos);
    auto dir = *mTargetPos_d;
    dir -= pos;
    const f32 distance = dir.normalize();
    const f32 length = sead::Mathf::min(distance, 25.0f);
    const auto start = pos;
    const auto end = start + dir * length;

    using ksys::phys::ContactLayer;
    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::Arrow);
    query.setStartAndEnd(start, end);
    query.enableLayer(ContactLayer::EntityGround);
    query.enableLayer(ContactLayer::EntityGroundRough);
    query.enableLayer(ContactLayer::EntityGroundObject);
    query.enableLayer(ContactLayer::EntityTree);
    query.worldRayCast(ksys::phys::ContactLayerType::Entity);
    return query.hasHit();
}

}  // namespace uking::ai
