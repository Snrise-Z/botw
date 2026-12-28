#include "Game/Actor/System/actActorSteepContactList.h"
#include "Game/Actor/System/actCharacterControllerGroundHitContactList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::act {

ActorSteepContactList::~ActorSteepContactList() = default;

void ActorSteepContactList::clear() {
    mNumContacts = 0;
}

CharacterControllerGroundHitContactList::~CharacterControllerGroundHitContactList() = default;

void CharacterControllerGroundHitContactList::collect(ksys::act::Actor* actor) {
    auto* cc = actor->getCharacterController();
    if (!cc || !cc->hasGroundHit())
        return;

    mNumContacts = s32(u32(mNumContacts) + 1);
    // Query the ground normal, but record the cached steep-surface normal.
    sead::Vector3f ground_normal;
    cc->getGroundNormalMaybe(&ground_normal);

    const ksys::phys::MaterialMask material(static_cast<u32>(ksys::phys::Material::CharControl));
    const ksys::phys::MaterialMask other_material(static_cast<u32>(ksys::phys::Material::Stone));
    const auto& pos = cc->getGroundHitPosition();
    const auto& normal = cc->getGroundHitNormal();
    mContacts[0].setContactRecord(pos, normal, nullptr, other_material, material);
}

}  // namespace uking::act
