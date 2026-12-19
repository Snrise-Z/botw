#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace agl::lyr {
class RenderInfo;
}

namespace ksys::map {
class MapProperties;
}

namespace ksys::act {

class DebugModelMgr;
class BaseProc;

class ActorDebug {
    SEAD_SINGLETON_DISPOSER(ActorDebug)
    ActorDebug();
    virtual ~ActorDebug();

public:
    enum class Flag {
        /// Draws the link tag debug text for procs matching mNameFilter and mProfileId.
        DrawLinkTagInfo = 0x1,
        /// Counts the placement objects that are far enough to count as far models.
        CountFarModels = 0x2,
        /// Draws the link tag debug text for every matching proc, ignoring the state/job filter.
        IgnoreLinkTagFilter = 0x4,
        /// Draws the link tag debug text for all actors and link tags.
        DrawAllLinkTagInfo = 0x100,
        /// Skips drawing the mass renderer's models (MassRenderer::requestDraw).
        DisableMassRendererDraw = 0x4000,
        /// Enables the AutoPlacementMgr worker (AutoPlacementMgr::threadFn).
        EnableAutoPlacement = 0x10000,
        /// Enables enqueuing the frame calculation jobs (CalcFrameJob1/2).
        EnableFrameCalcJobs = 0x20000,
        /// Enables enqueuing the actor physics jobs.
        EnableActorPhysicsJobs = 0x40000,
        /// Loads the "Past" variants of the world's map and cluster renderer assets.
        LoadPastAssets = 0x10000000,
        /// Enables the model resource divide table (ModelResourceDivide::getModelResource).
        EnableModelResourceDivide = 0x20000000,
        /// Runs CalcQuestAndEventAndActorDeleteOrPreload / CalcWorldMgr in the frame calc jobs.
        EnableQuestAndWorldCalc = 0x40000000,
    };

    struct HashUnused {
        u32 hash = 0;
        u32 b;
    };

    const char* getNullStr(HashUnused* u);
    bool isProfileEnabled(const char* profile) const;
    bool hasFlag(Flag flag) const { return mFlags.isOn(flag); }

    /// Hands the properties of the map being loaded to the debug manager. The original has an
    /// empty body, so this does nothing in the release build; the name is inferred from its
    /// call sites (PlacementMgr::createMapsAndInitAndStartPlacementThread and
    /// OpenWorldStage::init).
    void setMapProperties(map::MapProperties* map_props);

    /// Draws the actor debug text for the current scene.
    void drawScene(agl::lyr::RenderInfo* renderInfo);

    /// Prints the link tag debug text for @a proc.
    void printLinkTagInfo(agl::lyr::RenderInfo* renderInfo, BaseProc* proc, const char* str);

    void* _28;                        // 0x28
    sead::TypedBitFlag<Flag> mFlags;  // 0x30
    u8 _34[0x13c];                    // 0x34
    /// Proc names are matched against this substring before any link tag text is drawn.
    sead::FixedSafeString<256> mNameFilter;  // 0x170
    /// Manages the models that the link tag debug text is drawn for.
    DebugModelMgr* mModelMgr;  // 0x288
    u8 _290[0x1c];             // 0x290
    /// Minimum ratio of the camera distance to an object's bounding radius for it to be counted
    /// as a far model.
    f32 mFarModelDistanceRatio;  // 0x2ac
    /// Number of placement objects that are far enough to count as far models.
    s32 mFarModelCount;           // 0x2b0
    u8 _2b4[0x5c];                // 0x2b4
    f32 mDispDistanceMultiplier;  // 0x310
    u8 _314[0xb0];                // 0x314
    /// Profile selected for the filtered link tag debug text, or -1 when no profile is selected.
    s32 mProfileId;  // 0x3c4
    u8 _3c8[0x60];   // 0x3c8
};
KSYS_CHECK_SIZE_NX150(ActorDebug, 0x428);

}  // namespace ksys::act
