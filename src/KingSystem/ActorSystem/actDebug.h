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

class Actor;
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

    /// A request that is handled at the end of postCalc(); set from the debug menu.
    enum class Request : s32 {
        None = 0,
        /// Clears the request without touching any actor.
        Clear = 1,
        /// Deletes every actor of the current stage.
        DeleteAllActors = 2,
    };

    /// Number of entries that the debug text board holds.
    static constexpr s32 cBoardEntryCount = 0x40;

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

    /// Creates the debug text board and the debug model manager.
    void init(sead::Heap* heap);

    /// Runs after the actor calculation jobs: follows the debug camera, handles deletion
    /// requests and updates the debug model manager.
    void postCalc();

    /// Updates the debug text board. The original symbol is unnamed (ActorDebug::__auto1), so the
    /// only thing that is known about it is that it updates the debug text board.
    void __auto1();

    /// Draws the actor debug text for the current scene.
    void drawScene(agl::lyr::RenderInfo* renderInfo);

    /// Prints the link tag debug text for @a proc.
    void printLinkTagInfo(agl::lyr::RenderInfo* renderInfo, BaseProc* proc, const char* str);

private:
    /// Invoked through mMainDelegate for every actor tag: collects the debug information of the
    /// tag's actor and fills in the debug text board.
    void main(ActorTag* tag);
    /// Callbacks handed to the debug text board. They do nothing; the board invokes them for
    /// entries that were registered with a progress delegate.
    void onActorTagA(ActorTag* tag) {}
    void onActorTagB(ActorTag* tag) {}
    void onActorTagC(ActorTag* tag) {}

public:
    /// The actor that was picked in the debug menu, or nullptr. Not read by any decompiled
    /// function yet.
    Actor* mPickedActor = nullptr;    // 0x28
    sead::TypedBitFlag<Flag> mFlags;  // 0x30
    /// Not read by any decompiled function yet.
    u32 mUnused34 = 0;  // 0x34
    /// Not read by any decompiled function yet.
    sead::Vector2f mUnused38{sead::Vector2f::zero};  // 0x38
    /// Not read by any decompiled function yet.
    u32 mUnused40 = 0;  // 0x40
    /// Text buffer that the debug text of the picked actor is written to.
    sead::FixedSafeString<256> mText;  // 0x48
    /// Not read by any decompiled function yet.
    s32 mUnused160 = 0;  // 0x160
    /// Not read by any decompiled function yet.
    s32 mUnused164 = 0;  // 0x164
    /// Heap that the debug board and the debug model manager are allocated on.
    sead::Heap* mHeap = nullptr;  // 0x168
    /// Proc names are matched against this substring before any link tag text is drawn.
    sead::FixedSafeString<256> mNameFilter;  // 0x170
    /// Manages the models that the link tag debug text is drawn for.
    DebugModelMgr* mModelMgr = nullptr;  // 0x288
    /// Link to the actor that the debug information is shown for.
    BaseProcLink mPickedProcLink;  // 0x290
    /// Map object that belongs to mPickedActor. Not read by any decompiled function yet.
    map::Object* mPickedObject = nullptr;  // 0x2a0
    /// Not read by any decompiled function yet.
    s32 mUnused2a8 = -1;  // 0x2a8
    /// Minimum ratio of the camera distance to an object's bounding radius for it to be counted
    /// as a far model.
    f32 mFarModelDistanceRatio = 40.0f;  // 0x2ac
    /// Number of placement objects that are far enough to count as far models.
    s32 mFarModelCount = 0;  // 0x2b0
    /// Not read by any decompiled function yet.
    sead::FixedSafeString<64> mUnused2b8;  // 0x2b8
    f32 mDispDistanceMultiplier = 1.0f;    // 0x310
    /// Invoked for every actor tag.
    sead::Delegate1<ActorDebug, ActorTag*> mMainDelegate{this, &ActorDebug::main};  // 0x318
    /// Progress delegates handed to the debug text board.
    sead::Delegate1<ActorDebug, ActorTag*> mBoardDelegateA{this,
                                                           &ActorDebug::onActorTagA};  // 0x338
    sead::Delegate1<ActorDebug, ActorTag*> mBoardDelegateB{this,
                                                           &ActorDebug::onActorTagB};  // 0x358
    sead::Delegate1<ActorDebug, ActorTag*> mBoardDelegateC{this,
                                                           &ActorDebug::onActorTagC};  // 0x378
    /// Not read by any decompiled function yet.
    u32 mUnused398 = 0;  // 0x398
    /// Not read by any decompiled function yet.
    u64 mUnused3a0 = 0;  // 0x3a0
    /// Not read by any decompiled function yet.
    u32 mUnused3a8 = 0;  // 0x3a8
    /// Link to the actor that the debug camera is attached to.
    BaseProcLink mDebugCameraProcLink;  // 0x3b0
    /// Not read by any decompiled function yet.
    s32 mUnused3c0 = -1;  // 0x3c0
    /// Profile selected for the filtered link tag debug text, or -1 when no profile is selected.
    s32 mProfileId = -1;  // 0x3c4
    /// Debug text board; created by init().
    ActorDebugBoard* mBoard;  // 0x3c8
    /// The actors of the actor tag that main() was last invoked for.
    BaseProc* mTagProcA = nullptr;  // 0x3d0
    /// The actors of the actor tag that main() was last invoked for.
    BaseProc* mTagProcB = nullptr;  // 0x3d8
    /// Reset to an empty string by main(). Not read by any decompiled function yet.
    sead::SafeString mTagName;  // 0x3e0
    /// Reset to the origin by main(). Not read by any decompiled function yet.
    sead::Vector3f mTagPos;  // 0x3f0
    /// Not read by any decompiled function yet.
    u32 mUnused3fc = 0;  // 0x3fc
    /// Not read by any decompiled function yet.
    bool mUnused400 = true;  // 0x400
    /// Not read by any decompiled function yet.
    bool mUnused401 = false;  // 0x401
    /// Not read by any decompiled function yet.
    bool mUnused402 = false;  // 0x402
    /// Not read by any decompiled function yet.
    f32 mUnused404 = 0.004f;  // 0x404
    /// Not read by any decompiled function yet.
    s32 mUnused408 = 100;              // 0x408
    Request mRequest = Request::None;  // 0x40c
    /// Bitmap of the profiles that are enabled; bit i of word i / 32 belongs to profile i.
    sead::SafeArray<u32, 4> mProfileBitmap{};  // 0x410
    /// Whether every profile is enabled, ignoring mProfileBitmap.
    bool mEnableAllProfiles = true;  // 0x420
    /// Not read by any decompiled function yet.
    s32 mUnused424 = 0;  // 0x424
    /// Not read by any decompiled function yet.
    u8 _428[8];  // 0x428
};
KSYS_CHECK_SIZE_NX150(ActorDebug, 0x430);

}  // namespace ksys::act
