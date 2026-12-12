#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

// TODO: incomplete. Only the singleton disposer and the constructor are implemented so far.
class SceneMgr {
    SceneMgr() = default;
    SEAD_SINGLETON_DISPOSER(SceneMgr)

public:
    virtual ~SceneMgr();

private:
    sead::FixedSafeString<256> mMapName;   // 0x28
    sead::FixedSafeString<64> mStageName;  // 0x140
};
KSYS_CHECK_SIZE_NX150(SceneMgr, 0x198);

}  // namespace uking
