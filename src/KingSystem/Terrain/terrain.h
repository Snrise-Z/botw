#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Terrain/teraSystem.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
class OverlayArena;
}

namespace ksys::tera {

class System;
class Tera;
/// Not decompiled yet; only pointer passing is needed for now.
class FieldManager;

// TODO: incomplete. Only the parts used by uking::TerrainScene are modelled so far.
// The class is only known as `Terrain` from the function list; its namespace is a guess.
class Terrain {
public:
    struct LoadArg {
        sead::SafeString name;  // 0x00
        System* system;         // 0x10
        bool flag;              // 0x18
        u8 _19[7];              // 0x19
    };
    KSYS_CHECK_SIZE_NX150(LoadArg, 0x20);

    static Terrain* instance() { return sInstance; }

    Tera* getTera() const { return mTera; }

    /// Toggles the flag that marks the currently loaded .tscb as a field .tscb.
    static void setIsField(Terrain* terrain, bool is_field);

    static void doLoadTscbMaybe(Terrain* terrain, sead::Heap* heap, u8* data, u32 size,
                                const LoadArg* arg, bool flag);

    /// Returns the grass renderer owned by the terrain core.
    Core::Grass* getGrass() const;

    /// Returns the field manager pointer stored in the terrain data.
    FieldManager* getFieldManager() const;
    /// Resets the field data of @a manager.
    static void resetFieldData(FieldManager* manager);

private:
    static Terrain* sInstance;

    // Also covers the singleton disposer member that the original class declares at 0x300.
    u8 _0[0x2e0];

public:
    ksys::OverlayArena* mArena;   // 0x2e0
    ksys::OverlayArena* mArena2;  // 0x2e8

private:
    u8 _2f0[0xa50 - 0x2f0];

public:
    Tera* mTera = nullptr;  // 0xa50
    u32 mFlags;             // 0xa58

private:
    u8 _a5c[0x4];
};
KSYS_CHECK_SIZE_NX150(Terrain, 0xa60);

}  // namespace ksys::tera

namespace ksys {

/// Sets the terrain streamer's camera look-at position.
void terrainSetCameraLookAtPos(const sead::Vector3f& pos);

/// Returns whether the resources around @a pos (named @a name) have finished loading.
bool isResourceLoadDone(const sead::Vector3f& pos, const sead::SafeString& name);

}  // namespace ksys
