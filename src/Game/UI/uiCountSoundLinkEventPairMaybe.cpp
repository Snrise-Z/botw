#include "Game/UI/uiCountSoundLinkEventPairMaybe.h"

#include "KingSystem/System/UI/euiScreen.h"

namespace uking::ui {

CountSoundLinkEventPairMaybe::CountSoundLinkEventPairMaybe(eui::Screen* screen)
    : mScreen(screen), mCurrentEvent(nullptr) {}

// NON_MATCHING: The original spills the event index before checking the array bounds.
void CountSoundLinkEventPairMaybe::setTexts(s32 index, const sead::SafeString& start,
                                            const sead::SafeString& end) {
    auto& pair = mEvents[index];
    pair.start = start;
    pair.end = end;
}

static void invokeEvent(eui::Screen* screen, const sead::SafeString& event) {
    const char* name = event.cstr();
    screen->invokeSoundLink2Event_(name);
}

// NON_MATCHING: The compiler avoids spilling the index and loads the current pair later.
void CountSoundLinkEventPairMaybe::invokeStartEvent(s32 index) {
    if (!mScreen)
        return;

    auto& pair = mEvents[index];
    if (mCurrentEvent && mCurrentEvent != &pair)
        invokeEvent(mScreen, mCurrentEvent->end);
    invokeEvent(mScreen, pair.start);
    mCurrentEvent = &pair;
}

void CountSoundLinkEventPairMaybe::invokeEndEventAndClear() {
    if (!mScreen || !mCurrentEvent)
        return;

    invokeEvent(mScreen, mCurrentEvent->end);
    mCurrentEvent = nullptr;
}

}  // namespace uking::ui
