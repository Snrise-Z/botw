#pragma once

#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::action {
class DemoVoiceTrigger;
}

namespace ksys::evt {

/// Event that plays back a movie.
class EventMovie : public Event {
    SEAD_RTTI_OVERRIDE(EventMovie, Event)
public:
    EventMovie(const InitArg& arg);
    ~EventMovie() override;

private:
    /// The categories of sub-iters found in the event info byaml, in the order they are read.
    enum Category {
        Category_TimelineVoice = 0,
        Category_XlinkEmits = 1,
        Category_UiTexts = 2,
        Category_FadeOuts = 3,
        Category_TimelineRumble = 4,
        Category_Num = 5,
    };

    /// A voice trigger action and whether it is currently playing.
    struct VoiceTrigger {
        uking::action::DemoVoiceTrigger* trigger = nullptr;  // 0x00
        bool active = false;                                 // 0x08
    };

    /// An entry of one of the per-category arrays.
    struct Entry {
        u32 state = 0;                // 0x00: 0 = idle, 1 = active, 2 = finished
        VoiceTrigger* obj = nullptr;  // 0x08
    };

    sead::FixedSafeString<64> mMoviePath;             // 0x620
    sead::Buffer<Entry> mTimelineObjs[Category_Num];  // 0x678
    sead::Buffer<VoiceTrigger> mVoiceTriggers;        // 0x6c8
    al::ByamlIter mTimelineIters[Category_Num];       // 0x6d8
    f32 mMovieFrame;                                  // 0x728
    u32 mVoiceCount;                                  // 0x72c
};
KSYS_CHECK_SIZE_NX150(EventMovie, 0x730);

}  // namespace ksys::evt
