#pragma once

#include <prim/seadSafeString.h>

namespace evfl {
class ParamAccessor;
struct QueryArg;
}  // namespace evfl

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::event {

/// Returns the demo grade (0, 1 or 2) that should be used when the player gets an item, based on
/// the tags of the actor, the item that was last added to the pouch or the name that the query
/// parameters ask for.
int getItemGetDemoGrade(ksys::act::Actor* actor, const evfl::ParamAccessor* accessor);

/// Returns whether the actor's name matches the "ActorName" query parameter (or the
/// "CheckTargetActorName" parameter if it is set).
bool isTargetActorNameMatch(ksys::act::Actor* actor, const evfl::ParamAccessor* accessor);

bool isProfileWeaponBow(const sead::SafeString& profile);
bool isProfileArmor(const sead::SafeString& profile);
bool isProfileWeaponShield(const sead::SafeString& profile);
bool isProfileWeaponSwordOrSpear(const sead::SafeString& profile);

}  // namespace uking::event
