#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

class PartBase;

/// The control guide (the on-screen button hints) of a screen. A screen gives it the controls of a
/// control group and a list of entries; it then resolves the entries' message ids and button icons.
/// Only the parts that already decompiled screens use are declared here.
class ControlGuidePart {
public:
    ControlGuidePart();
    virtual ~ControlGuidePart();

    /// Allocates the guide entries for @a num_controls controls from @a heap.
    void init(sead::Heap* heap, s32 num_controls);
    /// Adds the entries that were queued by the screen since the last frame.
    void applyPendingEntries();
    /// Associates the guide at @a index with @a control.
    void setGuideControl(s32 index, PartBase* control);
    /// Resets every entry; @a force also resets the guides that are still animating.
    void clearEntries(bool force);

private:
    struct GuideControl {
        PartBase* mPart = nullptr;
        s32 mEntryId = -1;
    };
    KSYS_CHECK_SIZE_NX150(GuideControl, 0x10);

    struct GuideEntry {
        s32 mId = -1;
        sead::FixedSafeString<256> mMessageId;
        s32 mButtonIconFrame = 30;
        s32 mControlIndex = -1;
    };
    KSYS_CHECK_SIZE_NX150(GuideEntry, 0x128);

    s32 mNumGuides = 0;  // 0x08
    /// The name of the layout message set that the guide texts are looked up in.
    sead::FixedSafeString<256> mMessageSetName;  // 0x10
    bool mWaitForAllControls = false;            // 0x128
    sead::Buffer<GuideControl> mControls;        // 0x130
    sead::Buffer<GuideEntry> mEntries;           // 0x140
    bool mEntriesPending = false;                // 0x150
    bool mEntriesApplied = false;                // 0x151
};
KSYS_CHECK_SIZE_NX150(ControlGuidePart, 0x158);

}  // namespace uking::ui
