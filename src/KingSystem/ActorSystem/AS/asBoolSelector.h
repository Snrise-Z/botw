#pragma once

#include "KingSystem/ActorSystem/AS/asSelector.h"

namespace ksys::as {

/// Selector that dispatches on a boolean derived from the actor's state.
class BoolSelector : public Selector {
    SEAD_RTTI_OVERRIDE(BoolSelector, Selector)
public:
    BoolSelector(const InitArg& arg, s32 index, res::ASResource* resource);
    // Declared so that the class's vtable and runtime type information are emitted here.
    ~BoolSelector() override;

    static BoolSelector* make(const InitArg& arg, s32 value, res::ASResource* resource);

    s32 select() override;
};
KSYS_CHECK_SIZE_NX150(BoolSelector, 0x18);

}  // namespace ksys::as
