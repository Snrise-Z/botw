#include "Game/Actor/Action/actionAreaActorObserveByActorTag.h"

#include <codec/seadHashCRC32.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

AreaActorObserveByActorTag::AreaActorObserveByActorTag(const InitArg& arg)
    : AreaActorObserve(arg) {}

// The tag string is destroyed explicitly: this makes the compiler keep the vtable pointer
// updates of the complete-object destructor instead of merging it with the base object
// destructor. The defaulted destructor would destroy the same member, but with the vtable
// updates optimised away.
AreaActorObserveByActorTag::~AreaActorObserveByActorTag() {
    mTag_m.~SafeStringBase<char>();
}

bool AreaActorObserveByActorTag::init_(sead::Heap* heap) {
    mTagHash = sead::HashCRC32::calcStringHash(mTag_m.cstr() ? mTag_m.cstr() : "");
    return AreaActorObserve::init_(heap);
}

void AreaActorObserveByActorTag::applyParams() {
    mTagHash = sead::HashCRC32::calcStringHash(mTag_m.cstr() ? mTag_m.cstr() : "");
}

void AreaActorObserveByActorTag::loadMapUnitParams() {
    getMapUnitParam(&mTag_m, "ActorTag");
}

bool AreaActorObserveByActorTag::isObserveTarget(ksys::act::ActorLinkConstDataAccess* accessor) {
    return accessor->hasTag(mTagHash);
}

}  // namespace uking::action
