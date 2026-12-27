#include "Game/Actor/AI/aiOctarockOptionRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::ai {

OctarockOptionRoot::OctarockOptionRoot(const InitArg& arg) : SimpleLiftable(arg) {}

// NON_MATCHING: the original inlines MessageReceiverLifted's destructor here (through
// SimpleLiftable's inline destructor); that destructor is defined out of line, so this one
// calls it instead. Codegen only.
OctarockOptionRoot::~OctarockOptionRoot() = default;

bool OctarockOptionRoot::init_(sead::Heap* heap) {
    return SimpleLiftable::init_(heap);
}

void OctarockOptionRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleLiftable::enter_(params);
}

void OctarockOptionRoot::leave_() {
    if (auto* physics = mActor->getPhysics())
        physics->disableAllContactLayers();
}

// NON_MATCHING: after releasing the accessor, the compiler masks the saved profile result to one
// bit instead of branching to separate true and false returns.
bool OctarockOptionRoot::RigidBodyFilter::invoke(ksys::phys::RigidBody* body,
                                                 ksys::phys::RigidBody* candidate) {
    if (!candidate)
        return false;
    auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(candidate->getUserTag());
    if (!tag)
        return false;
    ksys::act::ActorLinkConstDataAccess accessor;
    tag->acquireActor(&accessor);
    return ksys::act::isPlayerProfile(accessor);
}

void OctarockOptionRoot::loadParams_() {
    getStaticParam(&mIsBreakable_s, "IsBreakable");
    getStaticParam(&mIsMimicry_s, "IsMimicry");
}

}  // namespace uking::ai
