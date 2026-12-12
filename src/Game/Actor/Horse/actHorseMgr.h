#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// Manages the horses that the player has registered.
// TODO: incomplete. Only the functions and members needed so far are declared.
class HorseMgr {
    SEAD_SINGLETON_DISPOSER(HorseMgr)
public:
    /// Removes dead horse entries and returns the number of dead horses that remain.
    s32 compactAndCountDeadHorseEntries();

    /// Removes invalid entries and returns the number of registered horses that remain.
    s32 compactAndCountRegisteredHorses();

    /// Returns whether the given link refers to the currently owned horse.
    bool isActiveHorseLink(const ksys::act::BaseProcLink& link) const;

    /// Writes the ridden animal type of the currently owned horse to @a animal_type and returns
    /// the index of that horse, or -1 if there is no owned horse.
    s32 getOwnedHorseRiddenAnimalType(s32* animal_type);

    /// The horse the player owns.
    ksys::act::BaseProcLink& getOwnedHorseLink() { return mOwnedHorseLink; }
    /// The horse the player is currently riding.
    ksys::act::BaseProcLink& getRiddenHorseLink() { return mRiddenHorseLink; }

private:
    ksys::act::BaseProcLink mOwnedHorseLink;   // 0x20
    ksys::act::BaseProcLink mRiddenHorseLink;  // 0x30
};

}  // namespace uking::act
