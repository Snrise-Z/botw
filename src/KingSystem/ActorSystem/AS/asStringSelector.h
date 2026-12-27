#pragma once

#include "KingSystem/ActorSystem/AS/asSelector.h"

namespace ksys::as {

/// Selector whose value is a string looked up in the resource.
class StringSelector : public Selector {
    SEAD_RTTI_OVERRIDE(StringSelector, Selector)
public:
    StringSelector(const InitArg& arg, s32 index, res::ASResource* resource);

    static StringSelector* make(const InitArg& arg, s32 value, res::ASResource* resource);

    /// Looks the string returned by getValue() up in the resource.
    s32 select() override;
    /// Returns the string to look up in the resource. EventFlagSelector builds it from the state of
    /// its event flags.
    virtual const char* getValue(const InitArg& arg, res::ASResource* resource);
};
KSYS_CHECK_SIZE_NX150(StringSelector, 0x18);

}  // namespace ksys::as
