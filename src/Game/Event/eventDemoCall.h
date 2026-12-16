#pragma once

namespace ksys::act {
class Actor;
}

namespace uking {
struct CookItem;
}

namespace uking::event {

/// Starts the cooking demo event ("Demo001_0") for @a actor.
/// The two cook item arguments are not read by the event itself; it looks the result up from the
/// "CurrentCookResultHolder" AI tree variable instead.
bool callCookingDemo(ksys::act::Actor* actor, CookItem* cook_item, CookItem* cook_result);

}  // namespace uking::event
