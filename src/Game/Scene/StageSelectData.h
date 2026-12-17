#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

class StageSelectNode;

/// A stage-select entry. Entries form a tree: folders contain further entries, items are the
/// selectable leaves.
class StageSelectData {
public:
    SEAD_RTTI_BASE(StageSelectData)

    virtual ~StageSelectData() = default;

    /// Whether this entry is a folder that contains further entries.
    virtual bool isFolder() = 0;

    /// Whether this entry is a selectable leaf entry.
    virtual bool isItem() = 0;

    /// Number of entries in the pool.
    virtual s32 getNumNodes() const { return mNumNodes; }

    sead::SafeString mName;              // 0x008
    u8 _18[0x8];                         // 0x018
    s32 mNumNodes = 0;                   // 0x020
    StageSelectNode** mNodes = nullptr;  // 0x028
};

/// A single entry of the stage-select entry tree.
class StageSelectNode : public StageSelectData {};

}  // namespace uking
