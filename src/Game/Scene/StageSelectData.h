#pragma once

#include <heap/seadDisposer.h>
#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// A single entry of the stage-select data. Not decompiled yet.
class StageSelectNode;

/// The pool that holds the stage-select entries that the game has loaded.
class StageSelectData {
public:
    SEAD_RTTI_BASE(StageSelectData)

    virtual ~StageSelectData() = default;

    // The four virtuals between the destructor and getNumNodes() are not used by any decompiled
    // caller yet.
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();

    /// Number of entries in the pool.
    virtual s32 getNumNodes() const { return mNumNodes; }

    s32 mNumNodes = 0;                    // 0x020
    StageSelectNode** mNodes = nullptr;   // 0x028
};

/// Owns the pool of stage-select entries.
class StageSelectDataMgr {
    SEAD_SINGLETON_DISPOSER(StageSelectDataMgr)

public:
    StageSelectData* getData() const { return mData; }

private:
    virtual ~StageSelectDataMgr();

    StageSelectData* mData = nullptr;  // 0x028
};

}  // namespace uking
