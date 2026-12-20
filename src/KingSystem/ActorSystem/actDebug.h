#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl::lyr {
class RenderInfo;
}

namespace ksys::map {
class MapProperties;
class Object;
}  // namespace ksys::map

namespace ksys::act {

class ActorDebugBoard;
class BaseProc;
class DebugModelMgr;
struct ActorTag;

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
        /// Appends the display and load distances of the proc's map object (or, if it has none,
        /// its traverse distances) to the link tag debug text.
        DrawDispDistance = 0x8,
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
        /// The flags that the constructor enables. Three of the bits (0x8000, 0x80000 and
        /// 0x100000) are not tested by any decompiled function, so their meaning is unknown.
        Default = 0x20000000 | 0x100000 | 0x80000 | 0x40000 | 0x20000 | 0x10000 | 0x8000,
    };

    /// A request that postCalc() handles. Only postCalc() reads mRequest; no decompiled function
    /// writes it yet.
    enum class Request : s32 {
        None = 0,
        /// Clears the request without touching any actor.
        Clear = 1,
        /// Deletes every actor of the current stage.
        DeleteAllActors = 2,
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

    /// Runs after the actor calculation jobs: follows the debug camera, handles deletion
    /// requests and updates the debug model manager.
    void postCalc();

    /// Draws the actor debug text for the current scene.
    void drawScene(agl::lyr::RenderInfo* renderInfo);

    /// Prints the link tag debug text for @a proc.
    void printLinkTagInfo(agl::lyr::RenderInfo* renderInfo, BaseProc* proc, const char* str);

private:
    /// Invoked through mMainDelegate for every actor tag: collects the debug information of the
    /// tag's actor and fills in the debug text board.
    void main(ActorTag* tag);
    /// Empty handlers that the board delegates are constructed with.
    void onActorTagA(ActorTag* tag) {}
    void onActorTagB(ActorTag* tag) {}
    void onActorTagC(ActorTag* tag) {}

public:
    BaseProc* _28 = nullptr;                   // 0x28: written by main(), never read
    sead::TypedBitFlag<Flag> mFlags;           // 0x30
    u32 _34 = 0;                               // 0x34: never read
    sead::Vector2f _38{sead::Vector2f::zero};  // 0x38: never read
    u32 _40 = 0;                               // 0x40: never read
    /// Text buffer that the debug text of the picked actor is written to.
    sead::FixedSafeString<256> mText;  // 0x48
    s32 _160 = 0;                      // 0x160: never read
    s32 _164 = 0;                      // 0x164: never read
    /// Heap that the debug board and the debug model manager are allocated on. Only written by
    /// ActorDebug::init, so the constructor leaves it uninitialised.
    sead::Heap* mHeap;  // 0x168
    /// Proc names are matched against this substring before any link tag text is drawn.
    sead::FixedSafeString<256> mNameFilter;  // 0x170
    /// Manages the models that the link tag debug text is drawn for.
    DebugModelMgr* mModelMgr = nullptr;  // 0x288
    /// Link to the actor that the debug information is shown for.
    BaseProcLink mPickedProcLink;  // 0x290
    /// Map object that belongs to the picked proc. Not read by any decompiled function yet.
    map::Object* mPickedObject = nullptr;  // 0x2a0
    s32 _2a8 = -1;                         // 0x2a8: never read
    /// Minimum ratio of the camera distance to an object's bounding radius for it to be counted
    /// as a far model.
    f32 mFarModelDistanceRatio = 40.0f;  // 0x2ac
    /// Number of placement objects that are far enough to count as far models.
    s32 mFarModelCount = 0;              // 0x2b0
    sead::FixedSafeString<64> _2b8;      // 0x2b8: never read
    f32 mDispDistanceMultiplier = 1.0f;  // 0x310
    /// Invoked for every actor tag.
    sead::Delegate1<ActorDebug, ActorTag*> mMainDelegate{this, &ActorDebug::main};  // 0x318
    /// Delegates that are constructed with the empty handlers onActorTagA/B/C (at 0x7100d29a98,
    /// 0x7100d29a9c and 0x7100d29aa0). Only mBoardDelegateA is known to be handed to
    /// ksys::actorDebugAddBoard by main(); the roles of the other two are unknown.
    sead::Delegate1<ActorDebug, ActorTag*> mBoardDelegateA{this,
                                                           &ActorDebug::onActorTagA};  // 0x338
    sead::Delegate1<ActorDebug, ActorTag*> mBoardDelegateB{this,
                                                           &ActorDebug::onActorTagB};  // 0x358
    sead::Delegate1<ActorDebug, ActorTag*> mBoardDelegateC{this,
                                                           &ActorDebug::onActorTagC};  // 0x378
    u32 _398 = 0;  // 0x398: never read
    u64 _3a0 = 0;  // 0x3a0: never read
    u32 _3a8 = 0;  // 0x3a8: never read
    /// Link to the actor that the debug camera is attached to.
    BaseProcLink mDebugCameraProcLink;  // 0x3b0
    s32 _3c0 = -1;                      // 0x3c0: never read
    /// Profile selected for the filtered link tag debug text, or -1 when no profile is selected.
    s32 mProfileId = -1;  // 0x3c4
    /// Debug text board; not created by any decompiled function yet.
    ActorDebugBoard* mBoard;      // 0x3c8
    BaseProc* _3d0 = nullptr;     // 0x3d0: written by main(), never read
    map::Object* _3d8 = nullptr;  // 0x3d8: set by main(), never read
    /// Reset to an empty string by main(). Not read by any decompiled function yet.
    sead::SafeString mTagName;  // 0x3e0
    /// Reset to the origin by main(). Not read by any decompiled function yet.
    sead::Vector3f mTagPos;            // 0x3f0
    u32 _3fc = 0;                      // 0x3fc: never read
    bool _400 = true;                  // 0x400: never read
    bool _401 = false;                 // 0x401: never read
    bool _402 = false;                 // 0x402: never read
    f32 _404 = 0.004f;                 // 0x404: never read
    s32 _408 = 100;                    // 0x408: never read
    Request mRequest = Request::None;  // 0x40c
    /// Bitmap of the profiles that are enabled; bit i of word i / 32 belongs to profile i.
    sead::SafeArray<u32, 4> mProfileBitmap{};  // 0x410
    /// Whether every profile is enabled, ignoring mProfileBitmap.
    bool mEnableAllProfiles = true;  // 0x420
    s32 _424 = 0;                    // 0x424: never read
    u8 _428[8];                      // 0x428: never read
};
KSYS_CHECK_SIZE_NX150(ActorDebug, 0x430);

}  // namespace ksys::act
