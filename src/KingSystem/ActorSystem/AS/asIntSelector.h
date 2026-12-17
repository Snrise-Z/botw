#pragma once

#include "KingSystem/ActorSystem/AS/asSelector.h"

namespace ksys {
namespace act {
class Actor;
}
namespace res {
class ASResource;
}
namespace as {

/// Selector that computes an integer value from the actor's state or from the current map
/// (e.g. the dungeon number) and looks it up in the selector's resource.
class IntSelector : public Selector {
    SEAD_RTTI_OVERRIDE(IntSelector, Selector)
public:
    IntSelector(const InitArg& arg, s32 index, res::ASResource* resource);

    static IntSelector* make(const InitArg& arg, s32 value, res::ASResource* resource);

    static s32 getValue(act::Actor* actor, res::ASResource* resource);

    /// Looks the value computed by getValue() up in the resource.
    s32 select() override;

private:
    /// The value of the selector, or -1 if it could not be determined.
    s32 mValue = -1;  // 0x18
};
KSYS_CHECK_SIZE_NX150(IntSelector, 0x20);

}  // namespace as
}  // namespace ksys
