#pragma once

#include <container/seadPtrArray.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::map {

class Object;

/// A group of objects that are spawned and deleted together (a "SyncLink" group).
class GenGroup {
public:
    void spawn(Object* obj);
    void removeObject(Object* obj);

    /// Returns true if no object in the group has the given object id.
    bool hasNoObjectWithId(const s16* id) const;
    /// Sets or clears the hard-mode flag bit at @a flag on every object in the group.
    void changeHardModeFlag(const u32& flag, bool on);

    u32 mFlags = 0;             // 0x00
    u32 _04 = 0;                // 0x04
    s32 mNumObjects = 0;        // 0x08
    u32 _0c = 0;                // 0x0c
    sead::Atomic<u32> _10 = 0;  // 0x10
    sead::Atomic<u32> _14 = 0;  // 0x14
    struct Flags1c {
        u8 mHasEnemyOrNpc;  // 0x1c
        u8 _1d;             // 0x1d
        /// Set when every non-link-tag object in the group shares a single create-link source
        /// or a single delete-link source (read by PlacementLinkData::hasCreateOrDeleteLinks).
        u8 mHasCreateOrDeleteLinks;  // 0x1e
        u8 _1f;                      // 0x1f
        u32 _20;                     // 0x20
    };
    struct Flags24 {
        u32 _24;  // 0x24
        u32 _28;  // 0x28
    };

    u16 mNumLinkTags = 0;                // 0x18
    u8 mState = 0;                       // 0x1a
    u8 _1b = 0;                          // 0x1b
    Flags1c mFlags1c{};                  // 0x1c
    Flags24 mFlags24{};                  // 0x24
    u32 mLastUpdateFrame = 0;            // 0x2c
    f32 mDistanceToLoadSphere = 100.0f;  // 0x30
    sead::PtrArray<Object> mObjects;     // 0x38
};
KSYS_CHECK_SIZE_NX150(GenGroup, 0x48);

}  // namespace ksys::map
