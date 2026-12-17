#pragma once

#include "KingSystem/ActorSystem/AS/asSelector.h"

namespace ksys::as {

/// Selector that dispatches on a floating point value.
class FloatSelector : public Selector {
    SEAD_RTTI_OVERRIDE(FloatSelector, Selector)
public:
    FloatSelector(const InitArg& arg, s32 index, res::ASResource* resource);
    // Declared so that the class's vtable and runtime type information are emitted here.
    ~FloatSelector() override;

    static FloatSelector* make(const InitArg& arg, s32 value, res::ASResource* resource);

    s32 select() override;
    virtual f32 getValue(const InitArg& arg, bool flag, f32 value);
};
KSYS_CHECK_SIZE_NX150(FloatSelector, 0x18);

}  // namespace ksys::as
