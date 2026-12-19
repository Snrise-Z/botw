#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadHeap.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resModelTextureBinding.h"
#include "KingSystem/Resource/resPlacement.h"
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}

namespace ksys::act {

/// Loads and holds the models used to merge far actors (objects that are only visible from
/// afar) into a single merged actor.
class FarActorMerge {
public:
    FarActorMerge();
    ~FarActorMerge();

    /// Destroys the loaded models and releases the placement data.
    void cleanup();
    /// Loads the models for the pending entries.
    void loadModels();
    /// Sets the map type used to look up the placement data.
    void setMapType(const sead::SafeString& map_type, sead::Heap* heap);
    /// Requests a draw for every loaded entry.
    void requestDraw();
    /// Returns whether the actor identified by `hash` belongs to a loaded entry.
    bool isActorMerged(s32 hash) const;

private:
    enum class State : s32 {
        Empty = 0,
        Loaded = 1,
    };

    enum Flag : u8 {
        Flag_MapTypeSet = 1 << 0,
        Flag_Loaded = 1 << 1,
        Flag_All = Flag_MapTypeSet | Flag_Loaded,
    };

    /// Points into the placement data; describes one far actor group.
    /// The field at 0x08 is never read: in this build setMapType() only returns, so the placement
    /// table and the entries built from it are always empty.
    struct Source {
        s32 mBfresNameOffset;       // 0x00
        s32 mModelNameOffset;       // 0x04
        s32 _08;                    // 0x08
        s32 mNumHashes;             // 0x0c
        sead::Vector3f mTranslate;  // 0x10
    };

    struct Entry {
        State mState;                       // 0x00
        res::ResDerived mRes;               // 0x08
        gsys::Model* mModel;                // 0x58
        res::ModelTextureBinding mBinding;  // 0x60
        const Source* mSource;              // 0x98
        const s32* mHashes;                 // 0xa0
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0xa8);

    u8 mFlags = 0;                                               // 0x00
    u32 mLoadedMask = 0;                                         // 0x04
    res::Handle mRes;                                            // 0x08
    const res::PlacementTableHeader* mPlacementTable = nullptr;  // 0x58
    const res::PlacementEntry* mPlacementEntries = nullptr;      // 0x60
    sead::Buffer<Entry> mEntries;                                // 0x68
};

KSYS_CHECK_SIZE_NX150(FarActorMerge, 0x78);

}  // namespace ksys::act
