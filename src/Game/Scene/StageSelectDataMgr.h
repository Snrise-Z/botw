#pragma once

#include <heap/seadDisposer.h>

#include "Game/Scene/StageSelectData.h"

namespace uking {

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
