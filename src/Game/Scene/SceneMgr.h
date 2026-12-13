#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

// TODO: incomplete. Only the singleton disposer, the constructor and a few lookups are
// implemented so far.
class SceneMgr {
    SceneMgr() = default;
    SEAD_SINGLETON_DISPOSER(SceneMgr)

public:
    virtual ~SceneMgr();

    void nullsub_2605();

    /// Looks up the translation of a named point (`pos_name`) in the map static mubin that
    /// belongs to `stage_name` (optionally restricted to `map_name`).
    bool getMapPosition(const sead::SafeString& pos_name, sead::Vector3f* out,
                        const sead::SafeString& stage_name, const sead::SafeString* map_name);

    const sead::SafeString& getStageName() const { return mStageName; }

private:
    sead::FixedSafeString<256> mMapName;   // 0x28
    sead::FixedSafeString<64> mStageName;  // 0x140
};
KSYS_CHECK_SIZE_NX150(SceneMgr, 0x198);

}  // namespace uking
