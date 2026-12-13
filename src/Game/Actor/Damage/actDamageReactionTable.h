#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::act {

/// Table of damage reactions, loaded from DamageParam/DamageReactionTable.bxml.
///
/// Every entry is identified by the hash of a reaction list's name and stores, for each attack
/// material (Edge, Blunt, Arrow), a bit set of the reaction types that should be played.
class DamageReactionTable {
public:
    DamageReactionTable();

    /// Parses DamageParam/DamageReactionTable.bxml into mBuffer. The temporary resource is
    /// released before returning.
    bool load(sead::Heap* heap);

    void freeBuffer();

    /// Returns the index of the reaction with the given name in mBuffer, or -1 if there is none.
    s32 getIndex(const sead::SafeString& name) const;

    /// Per-material reaction bit set: one byte per attack material, one bit per reaction type.
    /// The bit index is the index of the reaction's parameter in the material's parameter object
    /// in DamageReactionTable.bxml.
    struct Reaction {
        u32 mNameHash;                           // 0x0
        sead::SafeArray<u8, 3> mReactions = {};  // 0x4, one byte per material
    };

    ksys::res::Handle mHandle;       // 0x0
    sead::Buffer<Reaction> mBuffer;  // 0x50
};
KSYS_CHECK_SIZE_NX150(DamageReactionTable, 0x60);

}  // namespace uking::act
