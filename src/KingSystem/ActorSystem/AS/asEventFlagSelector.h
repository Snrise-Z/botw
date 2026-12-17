#pragma once

#include <container/seadBuffer.h>

#include "KingSystem/ActorSystem/AS/asStringSelector.h"

namespace ksys::as {

/// Selector that dispatches on the state of a set of event flags.
class EventFlagSelector : public StringSelector {
    SEAD_RTTI_OVERRIDE(EventFlagSelector, StringSelector)
public:
    EventFlagSelector(const InitArg& arg, s32 index, res::ASResource* resource);
    ~EventFlagSelector() override;

    static EventFlagSelector* make(const InitArg& arg, s32 value, res::ASResource* resource);

    bool init(const InitArg& arg) override;
    s32 select() override;
    const char* getValue(const InitArg& arg, res::ASResource* resource) override;

private:
    /// Event flag identifiers to test, combined with the current game data state.
    sead::Buffer<s32> mEventFlags;  // 0x18
};
KSYS_CHECK_SIZE_NX150(EventFlagSelector, 0x28);

}  // namespace ksys::as
