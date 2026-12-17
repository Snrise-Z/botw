#pragma once

#include "KingSystem/ActorSystem/AS/asSelector.h"

namespace ksys::as {

/// Selector whose value is a string looked up in the resource.
class StringSelector : public Selector {
    SEAD_RTTI_OVERRIDE(StringSelector, Selector)
public:
    StringSelector();

    s32 select() override;
    virtual const char* getValue(const InitArg& arg, res::ASResource* resource);
};
KSYS_CHECK_SIZE_NX150(StringSelector, 0x18);

}  // namespace ksys::as
