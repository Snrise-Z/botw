#include "Game/UI/uiManager.h"

#include <basis/seadNew.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeapMgr.h>
#include <prim/seadMemUtil.h>
#include <resource/seadResource.h>

#include "common/aglGPUMemBlock.h"

#include "Game/GameConfig.h"
#include "Game/Save/SaveSystem.h"
#include "Game/UI/UiShopMgr.h"
#include "Game/UI/uiDungeonMapState.h"
#include "Game/UI/uiFullSizeJpegTextureResource.h"
#include "Game/UI/uiHeartGaugeState.h"
#include "Game/UI/uiInitTarget.h"
#include "Game/UI/uiItemIconTexture.h"
#include "Game/UI/uiJpegTextureResource.h"
#include "Game/UI/uiLowPrioThreadMgr.h"
#include "Game/UI/uiMapAppDataMgr.h"
#include "Game/UI/uiMapTileTextureResource.h"
#include "Game/UI/uiPaneTable.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiPictureResource.h"
#include "Game/UI/uiPictureTextureResourceMaybe.h"
#include "Game/UI/uiSheikSensorGaugeState.h"
#include "Game/UI/uiSlateAppState.h"
#include "Game/UI/uiSwkbdMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/Resource/resEntryFactory.h"
#include "KingSystem/Resource/resSystem.h"
#include "KingSystem/System/DebugBoardTransceiverRef.h"
#include "KingSystem/System/DebugBoardTransceiverRef2.h"
#include "KingSystem/System/DebugBoardTransceiverRef3.h"
#include "KingSystem/System/MaskController.h"
#include "KingSystem/System/UIGlue.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking::ui {

// NON_MATCHING: the compiler assigns the temporaries of the resource-factory registrations to a
// different set of registers, re-materialises `this` for one call that the original reused, and
// schedules a few stores differently; the calls, their order and their arguments are identical.
void Manager::init(sead::Heap* heap) {
    ksys::ui::sShowRupeeCountScreen = reinterpret_cast<void*>(&showRupeeCountScreen);
    ksys::ui::sRequestRupeeScreenCountMode = reinterpret_cast<void*>(&requestRupeeScreenCountMode);
    ksys::ui::sIsRupeeScreenAddingRupee = reinterpret_cast<void*>(&isRupeeScreenAddingRupee);
    ksys::ui::sTriggerRupeeCountScreen = reinterpret_cast<void*>(&triggerRupeeCountScreen);
    ksys::ui::sCheckWeaponFreeSlotImpl = reinterpret_cast<void*>(&checkWeaponFreeSlotImpl);
    ksys::ui::sIncreasePouchNumImpl = reinterpret_cast<void*>(&increasePouchNumImpl);
    ksys::ui::sCheckVacancyItemImpl = reinterpret_cast<void*>(&checkVacancyItemImpl);
    ksys::ui::sGetItemValueImpl = reinterpret_cast<void*>(&getItemValueImpl);
    ksys::ui::sGetPorchNum = reinterpret_cast<void*>(&getPorchNum);
    ksys::ui::sGetPorchNumImpl = reinterpret_cast<void*>(&getPorchNumImpl);
    ksys::ui::sShowQuestStarted = reinterpret_cast<void*>(&showQuestStarted);
    ksys::ui::sShowQuestStepUpdated = reinterpret_cast<void*>(&showQuestStepUpdated);
    ksys::ui::sShowQuestCompleted = reinterpret_cast<void*>(&showQuestCompleted);
    ksys::ui::sIsQuestNameOpening = reinterpret_cast<void*>(&isQuestNameOpening);
    ksys::ui::sSetWasMenuEverOpened = reinterpret_cast<void*>(&setWasMenuEverOpened);
    ksys::ui::sFindDungeonNameForPositionImpl =
        reinterpret_cast<void*>(&findDungeonNameForPositionImpl);
    ksys::ui::sClearPouchCursor = reinterpret_cast<void*>(&clearPouchCursor);
    ksys::ui::sOpenMenuTab = reinterpret_cast<void*>(&openMenuTab);
    ksys::ui::sMarkGuideSeen = reinterpret_cast<void*>(&markGuideSeen);
    ksys::ui::sCheckSomeFlagImpl = reinterpret_cast<void*>(&checkSomeFlagImpl);
    ksys::ui::sIsUiMenuModeActive = reinterpret_cast<void*>(&isUiMenuModeActive);
    ksys::ui::sRequestPouchMenuOpen = reinterpret_cast<void*>(&requestPouchMenuOpen);
    ksys::ui::sRequestItemMenuOpen = reinterpret_cast<void*>(&requestItemMenuOpen);
    ksys::ui::sCalcFrame = reinterpret_cast<void*>(&uking::ui::calcFrame);
    ksys::ui::sAdvanceMenuCloseState = reinterpret_cast<void*>(&uking::ui::advanceMenuCloseState);
    ksys::ui::sCreateAndLoadScreenIfNeededImpl =
        reinterpret_cast<void*>(&createAndLoadScreenIfNeededImpl);
    ksys::ui::sIsScreenInStageUnloadListImpl =
        reinterpret_cast<void*>(&isScreenInStageUnloadListImpl);
    ksys::ui::sIsResidentScreenImplMaybe = reinterpret_cast<void*>(&isResidentScreenImplMaybe);
    ksys::ui::sSetPauseState = reinterpret_cast<void*>(&setPauseState);
    ksys::ui::sIsUiManagerPaused = reinterpret_cast<void*>(&isUiManagerPaused);
    ksys::ui::sSetScreensUpdateEnabled = reinterpret_cast<void*>(&setScreensUpdateEnabled);
    ksys::ui::sGetCookEffectItemNameMessage =
        reinterpret_cast<void*>(&getCookEffectItemNameMessage);
    ksys::ui::sIsDebugBoardInactiveMaybe = reinterpret_cast<void*>(&isDebugBoardInactiveMaybe);
    ksys::ui::sStopEventDemoMaybe = reinterpret_cast<void*>(&uking::ui::stopEventDemo);
    ksys::ui::sEncodeScreenshotJpeg = reinterpret_cast<void*>(&encodeScreenshotJpeg);
    ksys::ui::sClearUiControllerInputMaybe = reinterpret_cast<void*>(&clearUiControllerInputMaybe);
    ksys::ui::sControllerDebugDisplay = reinterpret_cast<void*>(&controllerDebugDisplay);
    ksys::ui::sSetOpTextScreenTextType = reinterpret_cast<void*>(&setOpTextScreenTextType);
    ksys::ui::sCloseFadeStatusScreenImpl = reinterpret_cast<void*>(&closeFadeStatusScreenImpl);
    ksys::ui::sSetErrorViewerOpen = reinterpret_cast<void*>(&setErrorViewerOpen);
    ksys::ui::sIsStableNpcOrHorseGodActor = reinterpret_cast<void*>(&isStableNpcOrHorseGodActor);
    ksys::ui::sLoadHorseLayoutAndColorInfoImpl =
        reinterpret_cast<void*>(&loadHorseLayoutAndColorInfoImpl);
    ksys::ui::sLoadHorseLayoutResImpl = reinterpret_cast<void*>(&loadHorseLayoutResImpl);
    ksys::ui::sHasHorseLayoutLoadFailureImpl =
        reinterpret_cast<void*>(&hasHorseLayoutLoadFailureImpl);
    ksys::ui::sUnloadHorseLayoutImpl = reinterpret_cast<void*>(&unloadHorseLayoutImpl);
    ksys::ui::sIsChallengeWinOpeningOrOpened =
        reinterpret_cast<void*>(&isChallengeWinOpeningOrOpened);
    ksys::ui::sIsCameraRuneInUse = reinterpret_cast<void*>(&isCameraRuneInUse);
    ksys::ui::sOpenOrCloseScreen83ImplMaybe =
        reinterpret_cast<void*>(&openOrCloseScreen83ImplMaybe);

    if (sUiInitTarget)
        sUiInitTarget->mFlag = false;

    {
        DebugBoardTransceiverRef2 transceiver_ref(mTransceiver);
        registerTransceiverToDebugBoardBroker2(mDebugBoardRef2, transceiver_ref);
    }
    {
        DebugBoardTransceiverRef transceiver_ref(mTransceiver);
        registerTransceiverToDebugBoardBroker1(mDebugBoardRef1, transceiver_ref);
    }
    {
        DebugBoardTransceiverRef3 transceiver_ref(mTransceiver);
        registerTransceiverToDebugBoardBroker3(mDebugBoardRef3, transceiver_ref);
    }

    mController = sead::DynamicCast<sead::Controller>(MaskController::instance()->getController(2));

    initControllerSettings();
    applyPadRepeatSettings(mController);

    loadStaticInfo(heap);

    if (checkLoadResource(&mLocationResHandle, "Map/MainField/Location.mubin"))
        parseLocations();
    if (checkLoadResource(&mMainFieldAreaResHandle, "UI/MapTex/MainFieldArea.byaml"))
        parseMainFieldAreas();

    LowPrioThreadMgr::createInstance(heap);
    if (LowPrioThreadMgr::instance())
        LowPrioThreadMgr::instance()->start("uiLowPrioThreadMgr", heap, 2, 0x14);

    UiPaneTable::createInstance(heap);
    if (UiPaneTable::instance())
        allocUiPaneTableMaybe(UiPaneTable::instance(), heap);

    PauseMenuDataMgr::createInstance(heap);
    if (PauseMenuDataMgr::instance())
        PauseMenuDataMgr::instance()->init(heap);

    createSlateAppStateInstance(heap);
    if (SlateAppState::instance())
        resetSlateAppStateMaybe();

    MapAppDataMgr::createInstance(heap);
    SheikSensorGaugeState::createInstance(heap);

    createDungeonMapStateInstanceMaybe(heap);
    if (DungeonMapState::instance())
        initDungeonMapFloorEntryTypesMaybe();

    SwkbdMgr::createInstance(heap);
    if (SwkbdMgr::instance())
        SwkbdMgr::instance()->init();

    HeartGaugeState::createInstance(heap);
    if (HeartGaugeState::instance())
        HeartGaugeState::instance()->setInitialDisplayFlags();

    UiShopMgr::createInstance(heap);
    if (UiShopMgr::instance())
        UiShopMgr::instance()->initStubbed();

    ksys::res::registerEntryFactory(new (heap) ksys::res::EntryFactory<ItemIconTexture>(1.0f, 0),
                                    "bitemico");
    ksys::res::registerEntryFactory(
        new (heap) ksys::res::EntryFactory<JpegTextureResource>(1.0f, 0), "jpg");
    mPictureEntryFactory = new (heap) ksys::res::EntryFactory<PictureResource>(1.0f, 0);
    ksys::res::registerEntryFactory(
        new (heap) ksys::res::EntryFactory<MapTileTextureResource>(1.0f, 0), "bmaptex");
    ksys::res::registerEntryFactory(
        new (heap) ksys::res::EntryFactory<PictureTextureResourceMaybe>(1.0f, 0), "bmapopen");
    ksys::res::registerEntryFactory(
        new (heap) ksys::res::EntryFactory<PictureTextureResourceMaybe>(1.0f, 0), "breviewtex");
    ksys::res::registerEntryFactory(
        new (heap) ksys::res::EntryFactory<PictureTextureResourceMaybe>(1.0f, 0), "bstftex");
    mFullSizeJpegEntryFactory =
        new (heap) ksys::res::EntryFactory<FullSizeJpegTextureResource>(1.0f, 0);

    const u64 old_flags = mPauseMenuFlags;
    mPauseMenuFlags = old_flags & 0xfffffcdfffffbdffULL;
    if ((old_flags & 0x18) == 0 && static_cast<u32>(mMenuType - 1) > 3 && mMenuState != 1) {
        setMenuStateData0(sMenuStateData);
        setMenuStateData1(sMenuStateData);
    }
    mPrevMenuType = -1;
    mPauseMenuFlags |= 0x1000000000ULL;

    if (SaveSystem::instance())
        SaveSystem::instance()->requestReload();

    initDurationTimerSeconds(&mTimer, 3.0f);
    initDurationTimerSeconds(&mTimer2, 15.0f);
    initDurationTimerSeconds(&mTimer3, 1.0f);

    const s32 num_guide_tips = sNumGuideTips;
    if (num_guide_tips > 0) {
        auto* nodes = new (heap, 8, std::nothrow) GuideTipNode[num_guide_tips];
        if (nodes) {
            mGuideTipNodes = nodes;
            for (s32 i = 0; i < num_guide_tips - 1; ++i)
                nodes[i].next = &nodes[i + 1];
            nodes[num_guide_tips - 1].next = nullptr;
            mGuideTipNodesBase = nodes;
            mNumGuideTipNodes = num_guide_tips;
        }
    }

    mCaptureTexture.initialize_(agl::TextureType::cTextureType_2D,
                                agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm, 0x100, 0x90,
                                1, 1, static_cast<agl::TextureAttribute>(0),
                                static_cast<agl::MultiSampleType>(0), true);

    const auto* texture_accessor = static_cast<const agl::TextureDataAccessor*>(&mCaptureTexture);
    const u32 storage_size = texture_accessor->mSurface.mStorageSize;
    const s32 alignment = texture_accessor->mSurface.mAlignment;

    const s32 management_size = sead::ExpHeap::getManagementAreaSize(0x20);
    mCaptureHeap = sead::ExpHeap::create(management_size + storage_size + 0x570d0,
                                         "uking::ui::CaputureJpegWork", heap, 8,
                                         sead::Heap::cHeapDirection_Forward, false);

    auto* work_block = new (mCaptureHeap, 8) agl::GPUMemBlock<u8>;
    work_block->allocBuffer_(0x24000, mCaptureHeap, 0x800, static_cast<agl::MemoryAttribute>(8));
    mCaptureMemAddr = agl::GPUMemAddrBase(*work_block, 0);
    mCaptureWorkBuffer = new (mCaptureHeap, 0x10) u8[34000];
    mCaptureWorkBuffer2 = new (mCaptureHeap, 0x20) u8[0x3c00];

    auto* texture_block = new (mCaptureHeap, 8) agl::GPUMemBlock<u8>;
    texture_block->allocBuffer_(storage_size, mCaptureHeap, alignment,
                                static_cast<agl::MemoryAttribute>(0));
    const agl::GPUMemAddrBase texture_addr(*texture_block, 0);
    mCaptureTexture.setImagePtr(texture_addr.getVoidAddr(), 0);

    mCaptureRenderTarget.applyTextureData(mCaptureTexture);
    mCaptureRenderTargetPtr = &mCaptureRenderTarget;
    mCaptureFrameBuffer.setVirtualSize({256.0f, 144.0f});
    mCaptureFrameBuffer.setPhysicalArea(0.0f, 0.0f, 256.0f, 144.0f);

    mCaptureHeap->adjust();

    loadInitialScreensMaybe();

    auto* config = uking::GameConfig::instance();
    mUiManagerFlag = config->isUiManagerFlagSet();
    mPrevUiManagerFlag = config->isUiManagerFlagSet();
    mEnableUiRenderLayer = config->mEnableUiRenderLayer;

    setRenderLayerFlag(8, true);
}

// NON_MATCHING: the 40.0f constant passed to setStickCrossThreshold is materialised one
// instruction earlier than in the original; every instruction (calls, arguments, stores) is
// otherwise identical.
void Manager::initControllerSettings() {
    static const PadRepeatSetting sDefaultPadRepeatSettings[6] = {
        {0xf0000, 0x3c, 0x3c, 0x09, 0x03, 0x3c, 0x01},
        {0xf00000, 0x3c, 0x3c, 0x09, 0x03, 0x3c, 0x01},
        {0xf000000, 0xc, 0xc, 0x09, 0x03, 0xc, 0x01},
        {0x3, 0xc, 0xc, 0x09, 0x00, 0xc, 0x00},
        {0x6000, 0xc, 0x8, 0x09, 0x03, 0xc, 0x01},
        {0x24, 0xc, 0x8, 0x09, 0x03, 0xc, 0x01},
    };
    for (s32 i = 0; i < 6; ++i) {
        PadRepeatSetting& dst = mPadRepeatSettings[i];
        const PadRepeatSetting& src = sDefaultPadRepeatSettings[i];
        dst.mButtonMask = src.mButtonMask;
        dst.mHoldFrames = src.mHoldFrames;
        dst.mRepeatFrames = src.mRepeatFrames;
        dst.mDelayFrames = src.mDelayFrames;
        dst.mPulseFrames = src.mPulseFrames;
        dst.mReleaseFrames = src.mReleaseFrames;
        dst.mFlags = src.mFlags;
    }

    mController->setLeftStickCrossThreshold(mLeftStickHoldThreshold, mLeftStickReleaseThreshold);

    auto* touch_controller = static_cast<TouchController*>(mController);
    touch_controller->mStickDeadZone = mTouchStickDeadZone;
    mStickCrossThreshold = 40.0f;
    if (mController)
        touch_controller->setStickCrossThreshold(40.0f);

    mPadRepeatTiming2 = mPadRepeatTiming0;
    mPadRepeatTiming3 = mPadRepeatTiming1;
}

bool Manager::addLocationInfo(s32 show_level, s32 type, const char* message_id,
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

// NON_MATCHING: codegen only: the original reads the entry's fields with conditional selects on
// the tryGet results and keeps the results in registers, while this version reads them into the
// pre-initialised stack slots; the original also tests the list's capacity as the loop head's
// first block (re-loading it every iteration) while this version tests it once before the loop
// and then checks the entry count per entry; the stack frame is 16 bytes smaller and the values
// are assigned to a different set of registers.
bool Manager::parseLocations() {
    if (!mLocationResHandle.requestedLoad() || !mLocationResHandle.isSuccess())
        return false;

    sead::DirectResource* resource = mLocationResHandle.getResource();
    if (!sead::IsDerivedFrom<sead::DirectResource>(resource))
        return false;

    al::ByamlIter root(resource->getRawData());
    if (!root.isValid())
        return false;

    mLocationInfos.clear();

    const s32 num_entries = root.getSize();
    if (num_entries < 1)
        return true;
    if (mLocationInfos.capacity() < num_entries)
        return true;

    for (s32 i = 0; i < num_entries; ++i) {
        al::ByamlIter entry;
        root.tryGetIterByIndex(&entry, i);
        if (!entry.isValid())
            continue;

        // Entries may omit any of the fields; keep the defaults for those.
        s32 show_level = -1;
        s32 type = -1;
        const char* message_id = nullptr;
        sead::Vector3f translation{0.0f, 0.0f, 0.0f};
        entry.tryGetIntByKey(&show_level, "ShowLevel");
        entry.tryGetIntByKey(&type, "Type");
        entry.tryGetStringByKey(&message_id, "MessageID");
        al::tryGetByamlV3f(&translation, entry, "Translate");

        if (!message_id)
            continue;

        if (!addLocationInfo(show_level, type, message_id, translation))
            return true;

        // Locations with show level 4 get a second entry that is shown at level 8.
        if (show_level == 4 && !addLocationInfo(8, type, message_id, translation))
            return true;
    }

    return true;
}

void Manager::applyPadRepeatSettings(sead::Controller* controller) {
    if (!controller)
        return;

    for (s32 i = 0; i < 6; ++i) {
        const PadRepeatSetting& setting = mPadRepeatSettings[i];
        controller->setPadRepeat(setting.mButtonMask, setting.mDelayFrames, setting.mPulseFrames);
    }
}

// The original method is empty: it only returns.
void Manager::stopEventDemo() {}

}  // namespace uking::ui
