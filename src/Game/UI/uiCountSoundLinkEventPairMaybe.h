#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Screen;
}

namespace uking::ui {

/// Plays a pair of sound-link events for a counter screen: the event that is triggered while the
/// count is running and the event that is triggered once the count reaches its target.
class CountSoundLinkEventPairMaybe {
public:
    explicit CountSoundLinkEventPairMaybe(eui::Screen* screen);
    virtual ~CountSoundLinkEventPairMaybe();

    /// Sets the start and end event names of the pair with the given index (0 or 1). An index
    /// that is out of range selects the first pair.
    void setTexts(s32 index, const sead::SafeString& start, const sead::SafeString& end);

    /// Triggers the start event of the pair with the given index. If another pair's event is
    /// still running, its end event is triggered first.
    void invokeStartEvent(s32 index);

    /// Triggers the end event of the pair that is currently running and clears it.
    void invokeEndEventAndClear();

private:
    struct EventPair {
        sead::SafeString start = sead::SafeString::cEmptyString;
        sead::SafeString end = sead::SafeString::cEmptyString;
    };

    eui::Screen* mScreen;
    sead::SafeArray<EventPair, 2> mEvents;
    EventPair* mCurrentEvent;
};
KSYS_CHECK_SIZE_NX150(CountSoundLinkEventPairMaybe, 0x58);

}  // namespace uking::ui
