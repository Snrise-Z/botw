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

    void setStageName(const sead::SafeString& stage_name);

    /// Looks up the translation and rotation of a named point (`pos_name`) in the map static
    /// mubin that belongs to `stage_name` (optionally restricted to `map_name`).
    /// `out` must point to two vectors: the translation followed by the rotation.
    bool getMapPosition(const sead::SafeString& pos_name, sead::Vector3f* out,
                        const sead::SafeString& stage_name, const sead::SafeString* map_name);

    /// Looks up a start position whose name matches `name` in the map static mubin of the
    /// current stage name. On success `map_name` receives the position's map name and
    /// `pos_name` its point name.
    bool findMapStaticStartPosByName(const sead::SafeString& name,
                                     sead::BufferedSafeStringBase<char>* map_name,
                                     sead::BufferedSafeStringBase<char>* pos_name);

    /// Builds the "CDungeon" name that corresponds to the current dungeon map name.
    bool makeCDungeonNameFromCurrentDungeon(sead::BufferedSafeStringBase<char>* out);

    /// Stores the DLC warp destination position and rotation in the game data flags.
    void setWarpDLCDestPosAndDegree(const sead::Vector3f& pos, const f32& degree);

    /// Empty hook run on the singleton by GameScene::~GameScene while the scene is torn down,
    /// right after GameOverPosMgr has been deleted. The original body only returns, so the name
    /// is inferred from the call site.
    void onGameSceneDestroyed();

    const sead::SafeString& getStageName() const { return mStageName; }

private:
    sead::FixedSafeString<256> mMapName;   // 0x28
    sead::FixedSafeString<64> mStageName;  // 0x140
};
KSYS_CHECK_SIZE_NX150(SceneMgr, 0x198);

}  // namespace uking
