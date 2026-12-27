#pragma once

#include <cstddef>

#include <controller/seadController.h>
#include <gfx/seadFrameBuffer.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadPtrUtil.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>

#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiKorokLocation.h"
#include "Game/UI/uiLocationInfo.h"
#include "Game/UI/uiLocationPointer.h"
#include "Game/UI/uiMapMarkerData.h"
#include "Game/UI/uiPadRepeatSetting.h"
#include "Game/UI/uiPerCoreTextureData.h"
#include "Game/UI/uiTouchController.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/System/DebugBoardBroker1TransceiverRef.h"
#include "KingSystem/System/DebugBoardBroker2TransceiverRef.h"
#include "KingSystem/System/DebugBoardBroker3TransceiverRef.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglGPUMemAddr.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"

namespace sead {
class Heap;
}

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace nn::ui2d {
class Pane;
}  // namespace nn::ui2d

namespace ksys::res {
class EntryFactoryBase;
}

namespace uking::ui {

class UiPaneTable;

/// Creates the heap that UI resources are allocated from.
sead::Heap* createUiHeap(sead::Heap* parent);
/// Returns the heap UI resources are allocated from.
sead::Heap* getHeap();

/// The game's UI manager (pause menu, HUD, map app, ...).
/// Not decompiled yet; only the layout needed by already decompiled code is declared here.
class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)

public:
    virtual ~Manager();

    void init(sead::Heap* heap);

    /// @return whether the pause control has any flag set.
    bool hasAnyPauseCtrlFlag();

    /// Refreshes the state of the menu and of the camera mode.
    void updateMenuStateAndCameraMode();

    /// Opens the camera rune's menu (the picture-mode controls).
    void requestCameraMenuOpen();

    /// Stores the current frame of @a animator in the field the scope guide reads.
    void saveScopeGuideValueMaybe(eui::Animator* animator);

    /// Restores the saved frame to the scanning line's loop animator, if present.
    void restoreScopeGuideValue(eui::Animator* animator);

    /// Runs one frame of the UI manager's update.
    void calcFrame();

    /// Advances the state of the menu close transition.
    void advanceMenuCloseState();

    /// @return whether the controller guide has entries to show.
    bool hasControllerTipEntriesMaybe();

    /// Stops the event demo. The original body is empty (0x7100a76420), so the demo is only
    /// affected by the state changes made before this call.
    void stopEventDemo();

private:
    void initControllerSettings();
    void applyPadRepeatSettings(sead::Controller* controller);
    bool loadStaticInfo(sead::Heap* heap);
    bool checkLoadResource(ksys::res::Handle* handle, const sead::SafeString& path);
    bool parseLocations();
    void parseMainFieldAreas();
    void loadInitialScreensMaybe();

    /// The list of location entries that is built from "Map/MainField/Location.mubin". The
    /// entries come from a fixed-capacity pool, so a free list threads the unused entries.
    /// No decompiled function sets the pool up, hence the capacity is still zero.
    class LocationInfoList : public sead::ListImpl {
    public:
        /// Takes the first free entry of the pool, or null if the pool is exhausted.
        LocationInfo* alloc() {
            LocationInfo* info = mFreeList;
            if (info)
                mFreeList = info->nextFree();
            return info;
        }

        void pushBack(LocationInfo* info) { sead::ListImpl::pushBack(&info->mListNode); }

        /// Returns the entry with the given index, or null if the index is out of range.
        LocationInfo* get(s32 index) const {
            sead::ListNode* node = nth(index);
            return node ? toInfo(node) : nullptr;
        }

        bool isFull() const { return mCount >= mCapacity; }
        s32 capacity() const { return mCapacity; }

        /// Unlinks every entry and puts it back on the free list.
        void clear() {
            sead::ListNode* node = mStartEnd.next();
            while (node != &mStartEnd) {
                sead::ListNode* next = node->next();
                sead::ListImpl::erase(node);
                LocationInfo* info = toInfo(node);
                info->reset();
                info->setNextFree(mFreeList);
                mFreeList = info;
                node = next;
            }
        }

    private:
        static LocationInfo* toInfo(sead::ListNode* node) {
            return reinterpret_cast<LocationInfo*>(
                sead::PtrUtil::addOffset(node, -offsetof(LocationInfo, mListNode)));
        }

        LocationInfo* mFreeList;  // 0x18
        u8 _20[8];                // 0x20
        s32 mCapacity;            // 0x28
    };
    KSYS_CHECK_SIZE_NX150(LocationInfoList, 0x30);

    /// Adds the given location to the location list.
    /// @return whether the entry could be added; the list is full otherwise.
    bool addLocationInfo(s32 show_level, s32 type, const char* message_id,
                         const sead::Vector3f& translation) {
        if (mLocationInfos.isFull())
            return false;

        LocationInfo* info = mLocationInfos.alloc();
        if (!info)
            return false;

        new (info) LocationInfo;
        mLocationInfos.pushBack(info);

        info->mShowLevel = show_level;
        info->mType = type;
        info->mMessageId = message_id;
        info->mTranslation = translation;
        return true;
    }

    /// One node of the pool that backs the guide-tip list. The compiler builds the pool as a
    /// singly linked free list, so only the first member is known.
    struct GuideTipNode {
        GuideTipNode* next;  // 0x00
        u8 _08[0x28];        // 0x08
    };
    KSYS_CHECK_SIZE_NX150(GuideTipNode, 0x30);

public:
    /// The list of map marker definitions that the UI manager parses from the game data.
    class MapMarkerDataList : public sead::ListImpl {
    public:
        /// Returns the first entry of the list, or null if the list is empty.
        MapMarkerData* front() const {
            sead::ListNode* node = sead::ListImpl::front();
            return node ? toEntry(node) : nullptr;
        }

        /// Returns the entry that follows @a entry, or null at the end of the list.
        MapMarkerData* next(const MapMarkerData* entry) const {
            sead::ListNode* node = entry->mListNode.next();
            return node == &mStartEnd ? nullptr : toEntry(node);
        }

    private:
        static MapMarkerData* toEntry(sead::ListNode* node) {
            return reinterpret_cast<MapMarkerData*>(
                sead::PtrUtil::addOffset(node, -offsetof(MapMarkerData, mListNode)));
        }

        MapMarkerData* mFreeList;  // 0x18
        u8 _20[8];                 // 0x20
        s32 mCapacity;             // 0x28
    };
    KSYS_CHECK_SIZE_NX150(MapMarkerDataList, 0x30);

    /// The list of location pointers that the UI manager parses from the game data's
    /// "LocationPointer" arrays.
    class LocationPointerList : public sead::ListImpl {
    public:
        /// Returns the entry with the given index, or null if the index is out of range.
        LocationPointer* get(s32 index) const {
            sead::ListNode* node = nth(index);
            return node ? toEntry(node) : nullptr;
        }

    private:
        static LocationPointer* toEntry(sead::ListNode* node) {
            return reinterpret_cast<LocationPointer*>(
                sead::PtrUtil::addOffset(node, -offsetof(LocationPointer, mListNode)));
        }

        LocationPointer* mFreeList;  // 0x18
        u8 _20[8];                   // 0x20
        s32 mCapacity;               // 0x28
    };
    KSYS_CHECK_SIZE_NX150(LocationPointerList, 0x30);

    /// The list of Korok locations that the UI manager parses from the game data's
    /// "KorokLocation" array.
    class KorokLocationList : public sead::ListImpl {
    public:
        /// Returns the entry with the given index, or null if the index is out of range.
        KorokLocation* get(s32 index) const {
            sead::ListNode* node = nth(index);
            return node ? toEntry(node) : nullptr;
        }

    private:
        static KorokLocation* toEntry(sead::ListNode* node) {
            return reinterpret_cast<KorokLocation*>(
                sead::PtrUtil::addOffset(node, -offsetof(KorokLocation, mListNode)));
        }

        KorokLocation* mFreeList;  // 0x18
        u8 _20[8];                 // 0x20
        s32 mCapacity;             // 0x28
    };
    KSYS_CHECK_SIZE_NX150(KorokLocationList, 0x30);

    // The singleton disposer buffer is the first member, so fields start at 0x28.
    u8 _28[0x38 - 0x28];  // 0x28

    /// Set while the UI manager is paused.
    bool mIsPaused;  // 0x38

    u8 _39[0xa4 - 0x39];  // 0x39

    /// The bonus effect that the player's armour currently grants and the timer it was granted
    /// for. Read by the player status up part and by the pause menu's info screen.
    s32 mBonusEffectId = 0;     // 0xa4
    s32 mBonusEffectLevel = 0;  // 0xa8
    f32 mBonusEffectTimer = 0;  // 0xac

    u8 _b0[0xcc - 0xb0];  // 0xb0

    /// The menu type that was active before the current one, or -1 if there is none.
    s32 mPrevMenuType;  // 0xcc

    u8 _d0[8];  // 0xd0

    /// Menu state words primed from the static menu state data when the UI manager starts.
    u64 mMenuStateData0;  // 0xd8
    u64 mMenuStateData1;  // 0xe0

    /// The map marker definitions parsed from the game data.
    MapMarkerDataList mMapMarkerDataList;  // 0xe8

    u8 _118[0x32d98 - 0x118];  // 0x118

    /// The location entries parsed from "Map/MainField/Location.mubin".
    LocationInfoList mLocationInfos;  // 0x32d98

    u8 _32dc8[0x40888 - 0x32dc8];  // 0x32dc8

    /// The location pointers parsed from the game data's "LocationPointer" arrays.
    LocationPointerList mLocationPointers;  // 0x40888

    u8 _408b8[0x54138 - 0x408b8];  // 0x408b8

    /// The Korok locations parsed from the game data's "KorokLocation" array.
    KorokLocationList mKorokLocations;  // 0x54138

    u8 _54168[0x649f0 - 0x54168];  // 0x54168

    /// The controller pad repeat settings are applied to.
    sead::Controller* mController;  // 0x649f0

    /// Pad-repeat settings copied from the static defaults by initControllerSettings.
    PadRepeatSetting mPadRepeatSettings[6];  // 0x649f8

    /// Left stick crossing thresholds applied to the controller.
    f32 mLeftStickHoldThreshold;     // 0x64a58
    f32 mLeftStickReleaseThreshold;  // 0x64a5c

    /// Dead-zone value copied to the touch controller by initControllerSettings.
    f32 mTouchStickDeadZone;  // 0x64a60

    u8 _64a64[8];  // 0x64a64

    /// Pad-repeat timing words; the second pair is refreshed from the first by
    /// initControllerSettings.
    u32 mPadRepeatTiming0;  // 0x64a6c
    u32 mPadRepeatTiming1;  // 0x64a70
    u32 mPadRepeatTiming2;  // 0x64a74
    u32 mPadRepeatTiming3;  // 0x64a78

    /// The UI's own message transceiver, registered with the debug board brokers.
    ksys::ActorMessageTransceiver mTransceiver;  // 0x64a80

    DebugBoardBroker2TransceiverRef mDebugBoardRef2;  // 0x64ad8
    DebugBoardBroker1TransceiverRef mDebugBoardRef1;  // 0x64ae8
    DebugBoardBroker3TransceiverRef mDebugBoardRef3;  // 0x64af8

    u8 _64b08[0x64b20 - 0x64b08];  // 0x64b08

    /// One texture per CPU core, used when decoding map tile textures.
    PerCoreTextureData mMapTileTextureData;  // 0x64b20

    /// One texture per CPU core, used when decoding picture (album/photo) textures.
    PerCoreTextureData mPictureTextureData;  // 0x64b40

    /// One texture per CPU core, used when decoding item icon textures.
    PerCoreTextureData mItemIconTextureData;  // 0x64b60

    /// Resource handle for "Map/MainField/Location.mubin".
    ksys::res::Handle mLocationResHandle;  // 0x64b80
    /// Resource handle for "UI/MapTex/MainFieldArea.byaml".
    ksys::res::Handle mMainFieldAreaResHandle;  // 0x64bd0

    u8 _64c20[0x64c24 - 0x64c20];  // 0x64c20

    /// Which UI menu mode is active: 0 means none, while already decompiled code treats 1..4 as
    /// a UI menu being open.
    u32 mMenuType;  // 0x64c24
    u32 _64c28;     // 0x64c28

    /// State of the menu open/close transition. 0 is closed, 1 means a menu open was requested.
    u32 mMenuState;  // 0x64c2c

    union {
        /// The UI state flags viewed as a 64-bit word (bits 32..63 reside in the bytes below).
        u64 mPauseMenuFlags;  // 0x64c30

        struct {
            /// Bit flags. Only the bits used by already decompiled code are named so far; 0x18
            /// hides the main screen gauges.
            u16 mStateFlags;  // 0x64c30

            u8 mMapAppStateFlags;  // 0x64c32
            u8 _64c33;
            u8 _64c34;
            u8 _64c35;
            u8 _64c36;
            u8 _64c37;
        };
    };

    /// Menu state. The map app is open when this is 5.
    u32 mState;  // 0x64c38

    /// Sub state of the menu state above, e.g. 7 while the map app's camera mode is set up.
    s32 mSubState;  // 0x64c3c

    u8 _64c40[0x20];  // 0x64c40

    /// Monotonically increasing game time used by UI code to schedule delayed actions.
    u32 mGameTime;  // 0x64c60

    u8 _64c64[0x64c78 - 0x64c64];  // 0x64c64

    /// The texture the save-screen capture is rendered into.
    agl::TextureData mCaptureTexture;  // 0x64c78
    /// The render target the capture texture is attached to.
    agl::RenderTargetColor mCaptureRenderTarget;  // 0x64da0
    /// The logical frame buffer describing the capture area.
    sead::LogicalFrameBuffer mCaptureFrameBuffer;  // 0x64f18
    /// Points at mCaptureRenderTarget; used by the capture code.
    agl::RenderTargetColor* mCaptureRenderTargetPtr;  // 0x64f38

    u8 _64f40[0x65138 - 0x64f40];  // 0x64f40

    /// Heap the capture texture's GPU memory and work buffers are allocated from.
    sead::Heap* mCaptureHeap;  // 0x65138
    /// GPU memory holding the capture texture.
    agl::GPUMemAddrBase mCaptureMemAddr;  // 0x65140
    u8* mCaptureWorkBuffer;               // 0x65158
    u8* mCaptureWorkBuffer2;              // 0x65160

    u8 _65168[0x65170 - 0x65168];  // 0x65168

    /// Entry factory used to create picture (album/photo) resources.
    ksys::res::EntryFactoryBase* mPictureEntryFactory;  // 0x65170
    /// Entry factory used to create full-size JPEG (photograph) resources.
    ksys::res::EntryFactoryBase* mFullSizeJpegEntryFactory;  // 0x65178

    u8 _65180[0x65190 - 0x65180];  // 0x65180

    DurationTimer mTimer;   // 0x65190
    DurationTimer mTimer2;  // 0x651ac

    u8 _651c4[0x65200 - 0x651c4];  // 0x651c4

    /// Free list of guide-tip nodes.
    GuideTipNode* mGuideTipNodes;  // 0x65200
    /// Base pointer of the guide-tip node pool.
    GuideTipNode* mGuideTipNodesBase;  // 0x65208
    s32 mNumGuideTipNodes;             // 0x65210

    u8 _65214[0x65384 - 0x65214];  // 0x65214

    /// Mirrors ksys::GameConfig::mUiManagerFlag.
    bool mUiManagerFlag;  // 0x65384
    /// Previous value of mUiManagerFlag.
    bool mPrevUiManagerFlag;  // 0x65385
    /// Mirrors ksys::GameConfig::mEnableUiRenderLayer.
    bool mEnableUiRenderLayer;  // 0x65386

    u8 _65387[0x65388 - 0x65387];  // 0x65387

    DurationTimer mTimer3;  // 0x65388

    u8 _653a0[8];  // 0x653a0

    /// Stick threshold applied to the controller by initControllerSettings.
    f32 mStickCrossThreshold;  // 0x653a8
};

/// 0x7100aa948c: returns whether the main screen's HUD and gauges should be shown.
bool isMainScreenHudVisible();

/// 0x7100aa8f10: returns whether the main screen gauges should stay hidden.
bool isMainScreenGaugeHidden();

/// 0x7100aa8f50: returns whether a screen is currently in the app (map) camera mode.
bool isAppCameraModeActiveMaybe();

/// Returns whether an overlay screen (e.g. the pause menu) is currently open.
bool isOverlayScreenOpenMaybe();

/// 0x7100aa8f30: returns whether an event is currently playing on the main screen.
bool isEventPlaying();

/// 0x7100aa8e5c: returns whether an overlay screen is being opened or is already open.
bool isOverlayScreenOpeningOrOpenMaybe();

/// 0x7100a9ba78: returns whether the given equipment-changed flag is set.
bool isEquipChangedFlagSet(s32 flag);

/// Sets the render layer flag identified by @a flag.
void setRenderLayerFlag(s32 flag, bool enabled);

/// 0x7100aa9808: hides the pane and queues it with the UI manager so that it is not drawn.
/// The body has not been decompiled yet; only its signature is known.
void hidePaneAndQueueMaybe(nn::ui2d::Pane* pane);

/// 0x7100aa94c4: shows or hides the pane of the given layout.
/// @return whether the pane's visibility changed.
bool setWidgetPaneVisible(eui::LayoutEx* layout, bool visible);

/// Resets (closes) the gameplay screens when the player is reset.
void resetScreensOnPlayerReset();

}  // namespace uking::ui
