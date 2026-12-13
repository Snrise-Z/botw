#pragma once
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"
namespace ksys::as {

/// Callback used by ASList::x_5 to read the current frame of a sequence slot.
f32 getSlotFrame(void* slot);
/// Callback used by ASList::x_5 to read the frame rate of a sequence slot.
f32 getSlotFrameRate(void* slot);

/// Callback used by ASList::x to test the state of an AS entry.
bool isEntryState(void* entry, const void* arg, s32 id, bool only_active);

class ASList {
public:
    /// Returns the name of the sequence at the given indices.
    const sead::SafeString& x_1(s32 a, s32 b) const;

    /// Returns the state flag of the sequence at the given indices.
    bool x_4(s32 a, s32 b);

    /// Finds the entry at the given indices and invokes @a func on it.
    /// Returns whether the entry exists and @a func returned true.
    bool x(s32 a1, const void* a2, s32 a3, s32 a4, bool (*func)(void*, const void*, s32, bool),
           s64 offset, bool a7) const;

    /// Returns the value the given callback computes for the sequence at the given indices.
    f32 x_5(s32 a, s32 b, f32 (*callback)(void*), s64 offset);
    /// Stores @a value on the sequence at the given indices. Returns whether it was stored.
    bool x_6(s32 a, s32 b, f32 value);

    void startAnimationMaybe(f32 a2, f32 a3, const sead::SafeString& animation, int a5, int a6,
                             bool a7);
    bool goLimpFromHeadShotMaybe(u32 a1, const sead::SafeString& a2, u32 a3);  // x_8
    s64 x_2(u32 a1, int a2, bool m, u32 a4);
    u8 sub_710115D3B8();
};

}  // namespace ksys::as
