#pragma once

#include "KingSystem/ActorSystem/AS/asSelector.h"

namespace ksys::as {

/// Selector that dispatches on a value derived from the actor's combo state.
class ComboSelector : public Selector {
    SEAD_RTTI_OVERRIDE(ComboSelector, Selector)
public:
    ComboSelector(const InitArg& arg, s32 index, res::ASResource* resource);
    // Declared so that the class's vtable and runtime type information are emitted here.
    ~ComboSelector() override;

    static ComboSelector* make(const InitArg& arg, s32 value, res::ASResource* resource);

    s32 select() override;
};
KSYS_CHECK_SIZE_NX150(ComboSelector, 0x18);

}  // namespace ksys::as
