#include "Game/Actor/Action/actionFreezedInIceWeapon.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

FreezedInIceWeapon::FreezedInIceWeapon(const InitArg& arg) : FreezedInIce(arg) {}

FreezedInIceWeapon::~FreezedInIceWeapon() = default;

void FreezedInIceWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mActor->getASList()->hasAS("FreezedInIce"))
        playAS("FreezedInIce", false, 0, 0, -1.0f);

    if (auto* physics = mActor->getPhysics())
        physics->enableModelEffect();

    if (auto* body = mActor->getMainBody())
        body->removeFromWorld();

    mActor->removeTgtFarBodiesFromWorld();

    if (auto* xlink = mActor->getXLink())
        xlink->mFlags |= static_cast<u32>(ksys::xlink::ActorEffects::Flag::Frozen);
}

void FreezedInIceWeapon::leave_() {
    if (auto* physics = mActor->getPhysics())
        physics->disableModelEffect();

    if (auto* body = mActor->getMainBody())
        body->addToWorld();

    mActor->addTgtFarBodiesToWorld();

    if (auto* xlink = mActor->getXLink())
        xlink->mFlags &= ~static_cast<u32>(ksys::xlink::ActorEffects::Flag::Frozen);
}

void FreezedInIceWeapon::loadParams_() {
    FreezedInIce::loadParams_();
}

}  // namespace uking::action
