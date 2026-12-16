#pragma once

#include <prim/seadDelegate.h>

#include "Game/Actor/Area/Action/actionAreaActorObserve.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// Observes the actors of a single "group" selected with the ActorGroupForObserveTag map unit
/// parameter. Each group is identified by a predicate that tests whether the observed actor
/// belongs to it.
class AreaActorObserveByGroup : public AreaActorObserve {
    SEAD_RTTI_OVERRIDE(AreaActorObserveByGroup, AreaActorObserve)
public:
    explicit AreaActorObserveByGroup(const InitArg& arg);
    ~AreaActorObserveByGroup() override;

    void applyParams() override;
    bool init_(sead::Heap* heap) override;
    void loadMapUnitParams() override;
    bool isObserveTarget(ksys::act::ActorLinkConstDataAccess* accessor) override;
    bool shouldIgnoreBody(const void* body) override;

protected:
    /// Returns whether the accessed actor is an arrow.
    bool isArrow(ksys::act::ActorLinkConstDataAccess* accessor);
    /// Returns whether the accessed actor is a weapon.
    bool isWeapon(ksys::act::ActorLinkConstDataAccess* accessor);
    /// Returns whether the accessed actor carries the chemical state flag of the third group.
    bool isChemicalStateFlag3(ksys::act::ActorLinkConstDataAccess* accessor);
    /// Returns whether the accessed actor is a rideable animal that is not currently being ridden.
    bool isIdleRideableAnimalMaybe(ksys::act::ActorLinkConstDataAccess* accessor);
    /// Returns whether the accessed actor is a flying arrow that nothing is holding.
    bool isUnheldFlyingArrow(ksys::act::ActorLinkConstDataAccess* accessor);

    // 0x60: one predicate per group, indexed by mGroupIndex.
    sead::Delegate1R<AreaActorObserveByGroup, ksys::act::ActorLinkConstDataAccess*, bool>
        mGroupPredicates[5];
    // 0x100
    s32 mGroupIndex = 0;
    // map_unit_param at offset 0x108
    const int* mActorGroupForObserveTag_m{};
};
KSYS_CHECK_SIZE_NX150(AreaActorObserveByGroup, 0x110);

}  // namespace uking::action
