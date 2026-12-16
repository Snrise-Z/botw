#include "Game/Actor/AI/behaviorHitIceBlockBreak.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace uking::behavior {

namespace {
/// Only ice blocks that carry this actor tag send the break message to the block they hit.
constexpr u32 cIceMakerBlockTag = 0xF42C303;
}  // namespace

/// Writes the message transceiver of the ice maker block that owns @a body to @a out and returns
/// whether the block carries the ice maker tag. @a iterator is not used by the original
/// implementation.
bool isIceMakerBlockBodyGetTransceiver(const ksys::phys::ContactPointInfo::Iterator* iterator,
                                       ksys::MesTransceiverId* out, ksys::phys::RigidBody* body) {
    if (!body)
        return false;

    auto* user_tag = body->getUserTag();
    if (!user_tag)
        return false;

    if (!sead::IsDerivedFrom<ksys::act::PhysicsUserTag>(user_tag))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    static_cast<ksys::act::PhysicsUserTag*>(user_tag)->acquireActor(&accessor);

    *out = *accessor.getMessageTransceiverId();
    return accessor.hasTag(cIceMakerBlockTag);
}

}  // namespace uking::behavior
