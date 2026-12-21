#pragma once

#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::map {

class Object;

/// How checkContainsObjWithName() compares the unit config name of an object against the string it
/// is given.
/// Only Equal is confirmed by decompiled code: every known caller passes the value 0. The other
/// values and their names are guesses based on the switch in the undecompiled body
/// (0x7100d51ad0) and they have not been verified.
enum class NameMatchType : s32 {
    /// The names must be equal.
    Equal = 0,
    /// The name must contain the string.
    Contains = 1,
    /// The name must start with the string.
    StartsWith = 2,
    /// The name must end with the string.
    EndsWith = 3,
};

/// A group of objects that are spawned and deleted together (a "SyncLink" group).
class GenGroup {
public:
    void spawn(Object* obj);
    void removeObject(Object* obj);

    /// Returns true if no object in the group has the given object id.
    bool hasNoObjectWithId(const s16* id) const;

    /// Returns whether the unit config name of any object in the group matches @a name according
    /// to @a match_type.
    /// The body (0x7100d51ad0) has not been decompiled yet; only its signature is known.
    bool checkContainsObjWithName(const sead::SafeString& name, NameMatchType* match_type) const;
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
