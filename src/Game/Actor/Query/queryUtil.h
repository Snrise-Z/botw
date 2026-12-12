#pragma once

#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
class InfoData;
}  // namespace ksys::act

namespace uking::query {

/// Predicate applied to an actor profile name.
using ProfilePredicate = bool (*)(const sead::SafeString&);

/// Checks whether the player has escaped from the "One-Hit Obliterator" quest area.
/// @param with_trial Whether to also account for the trial's player state.
/// @return 1 if the player has escaped, otherwise 0.
int hasEscapedOneHitObliteratorQuest(bool with_trial);

/// Returns the active timing of the "Ballad of Hero" quest.
int getBalladOfHeroActiveTiming();

/// Returns the equipment slot type for the given actor profile name.
int doCheckEquipItemType(ksys::act::InfoData* info, const sead::SafeString& profile);

/// Tests the actor profile with the same-group actor profile as a fallback.
bool testProfileIncludingSameGroupActor(ksys::act::Actor* actor, ProfilePredicate pred);

/// Checks whether the actor (or its same-group actor) has the given tag.
bool hasTagIncludingSameGroupActor(ksys::act::Actor* actor, const sead::SafeString& tag);

}  // namespace uking::query
