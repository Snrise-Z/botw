#pragma once

namespace ksys::act {
class Actor;
}

namespace uking {
struct CookItem;
}

namespace uking::event {

/// Starts the cooking demo event ("Demo001_0") for @a actor.
/// The function is not decompiled yet: the body only reads @a actor and passes it to the event
/// manager, so the two cook item arguments are unused. Their types are inferred from the only call
/// site (CookPotRoot), which passes the same CookItem to both.
bool callCookingDemo(ksys::act::Actor* actor, CookItem* cook_item, CookItem* cook_result);

}  // namespace uking::event
