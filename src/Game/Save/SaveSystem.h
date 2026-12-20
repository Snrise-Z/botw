#pragma once

#include <heap/seadDisposer.h>
#include <heap/seadFrameHeap.h>
#include <prim/seadDelegate.h>
#include <prim/seadDelegateEventSlot.h>
#include <prim/seadSafeString.h>
#include <time/seadDateTime.h>

#include "Game/UI/AlbumInfo.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldTimeMgr.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking {

namespace action {
class DisableAutoSavePausing;
class RestartStageFromGameOver;
}  // namespace action

namespace ui {
class ScreenSystemWindow01;
bool updateSaveSlotButtons(ScreenSystemWindow01* screen);
}  // namespace ui

class SaveSystem {
    SEAD_SINGLETON_DISPOSER(SaveSystem)

public:
    enum class State : u32 {
        Idle = 0,
        StartWriteSaveSlot = 1,
        WriteSaveSlot = 2,
        WriteCaptionJpeg = 3,
        WriteCaptionJpegDone = 4,
        LoadSaveSlot = 5,
        LoadSaveSlotCaptions = 6,
        LoadSaveSlotDone = 7,
        AutoSaveCountdown = 8,
        AutoSaveRequest = 9,
        AutoSaveStart = 0xa,
        AutoSaveWrite = 0xb,
        AutoSaveFinish = 0xc,
        AutoSaveDone = 0xd,
        StartSave = 0xe,
        StartSaveRetry = 0xf,
        SaveAlbumPicture = 0x10,
        /// The picture book photo has been handed to the save manager; the save callbacks reset
        /// the state once the picture has been written.
        RegisterPictureBookPhoto = 0x12,
        SavePictureBookImage = 0x14,
        WaitForPictureBookImageSave = 0x15,
        LoadOptionSave = 0x16,
        WaitForOptionSaveLoad = 0x17,
        LoadOptionSaveDone = 0x18,
        LoadOptionSaveFinish = 0x19,
        LoadTrackBlock = 0x1a,
        WaitForTrackBlockLoad = 0x1b,
        SaveTrackBlock = 0x1c,
        SaveTrackBlockNext = 0x1d,
        GameClearSaveStart = 0x1e,
        GameClearSaveBegin = 0x1f,
        FinishGameClearSave = 0x20,
        CalculateTrackBlockSaveNumberFlagHash = 0x21,
        SaveTrackBlockDone = 0x22,
        ResetGameData = 0x23,
        WaitForGameDataReset = 0x24,
        GameClearSaveDone = 0x25,
        GameClearSave = 0x26,
        LoadTrackBlockFile = 0x27,
        WaitForTrackBlockFileLoad = 0x28,
    };

    SaveSystem();
    virtual ~SaveSystem();

    void init();
    void calc();

    /// Asks the game data manager to reset the flags that are reset every time a stage is
    /// generated. Called right before the stage generation.
    void setGdmFlagsBeforeStageGen();
    /// Does nothing; called right after setGdmFlagsBeforeStageGen.
    void noop();

    bool requestReload();
    bool isFirstLaunch();

    /// Returns whether the save manager is idle and the save system has reached the idle state.
    bool isFinishedSaving();
    /// Same as isFinishedSaving; used to wait for a load to complete.
    bool loadDone();
    /// Requests an auto save for the game-clear sequence. @a flag is the name of the bool flag that
    /// marks the game as cleared.
    void requestAutoSaveForGameClear(const sead::SafeString& flag);

    /// Returns whether the save system is idle and no other system is busy with save data.
    bool isIdle_0();

    /// Writes the retry save data to the save buffer. Still undecompiled.
    bool setRetryData();

    State getState() const { return mState; }

    struct SaveSlotInfo {
        s32 mPictureIndices[0x30];           // 0x000
        sead::FixedSafeString<256> mStr0c0;  // 0x0c0
        sead::FixedSafeString<256> mStr1d8;  // 0x1d8
        sead::DateTime mDateTime;            // 0x2f0
        s32 mInfoNumber;                     // 0x2f8
        s32 mSlotNumber;                     // 0x2fc
        bool mIsValid;                       // 0x300
        bool mIsAutoSave;                    // 0x301
        bool mIsAmiiboItem;                  // 0x302
        bool mIsGameClear;                   // 0x303
        bool mIsHardMode;                    // 0x304
        u8 _305;                             // 0x305
        u8 _306[2];                          // 0x306
    };
    KSYS_CHECK_SIZE_NX150(SaveSlotInfo, 0x308);

    SaveSlotInfo* getSaveSlotInfo(s32 slot);

    /// Returns whether no save slot is selected: either the E3 demo is running (a fixed slot is
    /// used instead) or no save slot has been picked yet.
    bool hasNoSelectedSaveSlot();

    /// Saves the current game state into the save slot that selectSaveSlotToWrite picks.
    /// @return false when saving is not possible right now
    bool requestSave();

    /// Returns whether the save manager and the save system are both idle.
    bool isIdle();

    /// Triggers an auto save for the area the given actor belongs to.
    bool triggerAutoSaveFromArea(ksys::act::Actor* actor);

    /// Requests loading option.sav and loads the option flags.
    bool loadOptionsStart();

    /// Requests loading the save slot with the given save number.
    bool startLoad2(s32 save_slot);
    /// Requests loading the save file used by the E3 demo.
    bool requestLoadE3DemoSave();
    /// @param finish_pending_load  finish a load that is still in progress before requesting one
    bool requestLoadSlotMaybe(s32 save_slot, bool finish_pending_load);

    /// Requests a game data flag reset (blood moon policy).
    void setGameDataMgrResetFlag2();

    /// Writes the given JPEG data to a free album slot.
    bool saveAlbumPicture(const u8* data, const sead::SafeString& name, s32 data_size);
    bool registerPictureBookPhoto(const u8* data, const sead::SafeString& name, s32 data_size);

    /// Returns the album picture index of the given album slot, or -1 if there is none.
    s32 getAlbumPictureIndex(s32 index);
    /// Writes the save path into @a path and the album picture file name into @a name.
    /// @return the size of the picture, or -1 if the album slot has no picture.
    s32 getAlbumPicturePath(sead::BufferedSafeString* path, sead::BufferedSafeString* name,
                            s32 index);

    /// Removes the album picture index entry at @a index from the game data and the current save
    /// slot by shifting every following entry one place towards the front.
    void removeAlbumPictureIndexEntry(s32 index);

    /// Copies the album picture indices of the current save slot back into that slot and
    /// deselects the slot.
    void commitAlbumInfoToCurrentSlot();
    /// Invalidates every auto save slot. @return false while the save system is busy.
    bool invalidateAutoSaveSlots();
    /// Requests saving the current game state into the given save slot.
    bool requestSaveToSlot(s32 slot);
    /// Returns whether the most recently written save slot holds a hard mode save.
    bool isLatestSaveHardMode();
    /// Returns the number of the most recently written normal-mode save slot, or 8 if there is
    /// none.
    s32 getLatestNormalModeSaveSlot();

    /// Fills @a path and @a name with the picture book picture of the given actor.
    /// @return the size of the picture, or a negative value if there is none.
    s32 getPictureBookPicturePath(sead::BufferedSafeString* path, sead::BufferedSafeString* name,
                                  const sead::SafeString& actor_name);

    /// Fills @a path and @a name with the caption picture of the @a index-th most recently written
    /// save slot.
    /// @return the size of the caption picture, or a negative value if there is none.
    s32 getCaptionPicturePath(sead::BufferedSafeString* path, sead::BufferedSafeString* name,
                              s32 index);

private:
    friend class action::DisableAutoSavePausing;
    friend class action::RestartStageFromGameOver;
    friend class ui::ScreenSystemWindow01;
    friend bool ui::updateSaveSlotButtons(ui::ScreenSystemWindow01* screen);

    void updateSaveSlotInfoOnSave(ksys::gdt::Manager::ResetEvent* event);
    void callback(ksys::gdt::Manager::ResetEvent* event);
    void finishLoadCb(ksys::gdt::Manager::ResetEvent* event);
    void newDayCallback(const ksys::world::TimeMgr::NewDayEvent& event);
    void gdmResetCallback(ksys::gdt::Manager::ResetEvent* event);
    void gdmResetCallback2(ksys::gdt::Manager::ResetEvent* event);
    void loadAlbumPictureIndicesForSlot(s32 slot);
    /// Loads the option flags from the game data.
    /// @param force  load them even if they have already been loaded
    void loadOptions(bool force);

    /// Stops the player track reporter and returns the file number of its newest track block.
    s32 getTrackBlockFileNumberForSave();

    /// Returns the info of the save slot with the given number; numbers that are out of range
    /// refer to the first slot.
    SaveSlotInfo& slotInfo(s32 slot) {
        return mSaveSlotInfo[static_cast<u32>(slot) < 8 ? slot : 0];
    }

    /// Picks the save slot to write to.
    /// @param check_recency     check whether the most recently used slot was written recently
    /// @param pick_unused_slot  do not recycle an existing (valid) slot
    s32 selectSaveSlotToWrite(bool check_recency, bool pick_unused_slot);
    /// Selects the most recently written save slot.
    void selectLatestSaveSlot();
    /// Returns the save slot index of the @a index-th valid slot when the slots are ordered by
    /// recency, or -1 when there is no such slot.
    s32 getSlotIndexByRecency(s32 index, bool ignore_hard_mode);
    /// Same as getSlotIndexByRecency, but returns the info of that slot instead of its index.
    /// An invalid placeholder is returned when there is no such slot.
    SaveSlotInfo* getSlotInfoByRecency(s32 index, bool ignore_hard_mode);
    /// Counts the save slots that hold valid data.
    s32 countValidSaveSlots(bool ignore_hard_mode);
    /// Returns whether saving is currently not allowed. @a check_selected_rune also checks the
    /// rune the player has selected.
    bool isSaveBlocked(bool check_selected_rune);
    /// Requests loading option.sav. Returns whether the request was accepted.
    bool requestLoadOptionSaveMaybe();

    // Delegate targets that are handed to other managers so they can query or manipulate the
    // save system.
    bool tryAutoSave(bool request, bool check_event);
    void startAutoSaveTimer(f32 value);
    bool isBusy();
    s32 getPauseState();
    const sead::SafeString& getSaveMapName();

    // State machine steps. Bodies are implemented in the other parts of this file.
    void stateStartWriteSaveSlot();
    void stateWriteCaptionJpeg();
    void stateLoadSaveSlotCaptions();
    void stateStartAutoSave();
    void stateFinishGameClearSave();
    void stateLoadTrackBlockFile();
    void initA();
    void initC();
    void initE(s32 x);
    void init1A();
    void init1C();
    void init1D();
    void init1E();
    void calculateTrackBlockSaveNumberFlagHash();
    bool savePictureBookImage();
    void clearAllCbsAndResetFlagsToInitial(bool x);

    s32 mAutoSaveSlotNumber = 0;    // 0x028
    s32 mTargetSaveSlotNumber = 0;  // 0x02c
    s32 mSaveSlotNumber = 8;        // 0x030
    // The number of save attempts; the caption loader temporarily reuses it as the index of the
    // save slot whose captions are being loaded.
    s32 mSaveRetryCount = 0;        // 0x034
    u8 mFlags38 = 0;                // 0x038
    u8 _39[3];                      // 0x039
    State mState = State::Idle;     // 0x03c
    SaveSlotInfo mSaveSlotInfo[8];  // 0x040
    // The album object that is kept in sync with the save slots. ui::AlbumInfo and
    // ui::AlbumPictureIndexTable describe the same 0xfc-byte layout; it is declared as an
    // AlbumInfo because AlbumPictureIndexTable's header depends on SaveSystem::SaveSlotInfo.
    ui::AlbumInfo mAlbumInfo;  // 0x1880

    bool mOptionsValid = false;                      // 0x197c
    bool mBalloonTextOnOff = false;                  // 0x197d
    u8 _197e;                                        // 0x197e
    bool mCameraUpDownReverse = false;               // 0x197f
    bool mCameraRLReverse = false;                   // 0x1980
    bool mTextRubyOnOff = false;                     // 0x1981
    bool mJumpButtonChange = false;                  // 0x1982
    u8 _1983;                                        // 0x1983
    s32 mStickSensitivity = 0;                       // 0x1984
    bool mGyroOnOff = false;                         // 0x1988
    bool mMiniMapDirection = false;                  // 0x1989
    bool mAmiiboItemOnOff = false;                   // 0x198a
    bool mMainScreenOnOff = false;                   // 0x198b
    s32 mTextWindowChange = 1;                       // 0x198c
    s32 mVoiceLanguage = 0;                          // 0x1990
    s32 mPlayReportAllPlayTime = 0;                  // 0x1994
    s32 mTrackBlockFileNumber = 0;                   // 0x1998
    s32 mTrackBlockFileNumberHard = 0;               // 0x199c
    s32 mOptionLatestAoCVerPlayed = 0;               // 0x19a0
    bool mIsLastPlayHardMode = false;                // 0x19a4
    u8 _19a5[3];                                     // 0x19a5
    s32 mAudioChannelMono = 0;                       // 0x19a8
    s32 mAudioChannelStereo = 0;                     // 0x19ac
    s32 mAudioChannel5_1ch = 0;                      // 0x19b0
    s32 mAudioChannelOther = 0;                      // 0x19b4
    s32 mCtrlModeFree = 0;                           // 0x19b8
    s32 mCtrlModeExt = 0;                            // 0x19bc
    s32 mCtrlModeFullKey = 0;                        // 0x19c0
    s32 mCtrlModeHandheld = 0;                       // 0x19c4
    s32 mCtrlModeConsoleFree = 0;                    // 0x19c8
    s32 mCtrlModeConsoleExt = 0;                     // 0x19cc
    s32 mCtrlModeConsoleFullKey = 0;                 // 0x19d0
    s32 mPlayTimeHandheld = 0;                       // 0x19d4
    s32 mPlayTimeConsole = 0;                        // 0x19d8
    s32 mNexLastUploadSaveDataTime = 0;              // 0x19dc
    s32 mNexLastUploadTrackBlockTime = 0;            // 0x19e0
    s32 mNexLastUploadTrackBlockHardIndex = -1;      // 0x19e4
    s32 mNexLastUploadTrackBlockIndex = -1;          // 0x19e8
    s32 mNexUniqueIDUpper = 0;                       // 0x19ec
    s32 mNexUniqueIDLower = 0;                       // 0x19f0
    bool mNexIsPosTrackUploadAvailableCache = true;  // 0x19f4
    bool mNexIsSaveDataUploadAvailableCache = true;  // 0x19f5
    u8 _19f6[2];                                     // 0x19f6
    s32 mNexPosTrackUploadIntervalHoursCache = -1;   // 0x19f8
    s32 mNexSaveDataUploadIntervalHoursCache = -1;   // 0x19fc

    // The album info used while the game clear save is written; it collects the flag changes
    // that are applied to the game data once the save has been written.
    ui::AlbumInfo* mGameClearAlbumInfo = nullptr;        // 0x1a00
    sead::FrameHeap* mGameClearAlbumInfoHeap = nullptr;  // 0x1a08
    s32 mTrackBlockFileNumberToLoad = 0;                 // 0x1a10
    u32 _1a14 = 0;                                       // 0x1a14
    u8* mTrackBlockBuffer = nullptr;                     // 0x1a18
    f32 mPlayTime = 0;                                   // 0x1a20
    f32 mAutoSaveIntervalTimer = 0;                      // 0x1a24
    f32 mAutoSaveTimer = 0;                              // 0x1a28
    s32 mPlayTimeSeconds = 0x708;                        // 0x1a2c
    /// HashId of the area that last triggered an auto save.
    u32 mLastAutoSaveAreaHash = 0;                     // 0x1a30
    ksys::gdt::FlagHandle mGanonBeastNumFlag = {};     // 0x1a34
    ksys::gdt::FlagHandle mGanonBeastNumS32Flag = {};  // 0x1a38
    s32 mAutoSaveCountdown = 0;                        // 0x1a3c
    u8 _1a40 = 0;                                      // 0x1a40
    bool mIsAutoSavePending = false;                   // 0x1a41
    bool mIsSaveBlocked = false;                       // 0x1a42
    bool mIsAutoSave = false;                          // 0x1a43
    bool mIsSaveDisabled = false;                      // 0x1a44
    bool mShouldUpdateAlbumInfo = true;                // 0x1a45
    u8 _1a46[2];                                       // 0x1a46
    sead::DateTime mDateTime1a48;                      // 0x1a48
    u16 mFlags1a50 = 0;                                // 0x1a50
    u8 _1a52[2];                                       // 0x1a52
    s32 mTrackBlockSaveIndex = 0;                      // 0x1a54
    u8 _1a58[8];                                       // 0x1a58
    ksys::res::Handle mHandle;                         // 0x1a60
    sead::FixedSafeString<64> mPictureBookName;        // 0x1ab0

    sead::DelegateEvent<ksys::gdt::Manager::ResetEvent*>::Slot mUpdateSaveSlotInfoSlot;  // 0x1b08
    sead::DelegateEvent<ksys::gdt::Manager::ResetEvent*>::Slot mCallbackSlot;            // 0x1b78
    sead::DelegateEvent<ksys::gdt::Manager::ResetEvent*>::Slot mFinishLoadSlot;          // 0x1be8

    sead::DelegateR<SaveSystem, bool> mDelegate1c58;                               // 0x1c58
    sead::DelegateR<SaveSystem, s32> mDelegate1c78;                                // 0x1c78
    sead::Delegate2R<SaveSystem, bool, bool, bool> mDelegate1c98;                  // 0x1c98
    sead::Delegate1<SaveSystem, f32> mDelegate1cb8;                                // 0x1cb8
    sead::DelegateR<SaveSystem, const sead::SafeStringBase<char>&> mDelegate1cd8;  // 0x1cd8

    sead::DelegateEvent<const ksys::world::TimeMgr::NewDayEvent&>::Slot mNewDaySlot;  // 0x1cf8
    sead::DelegateEvent<ksys::gdt::Manager::ResetEvent*>::Slot mResetSlot;            // 0x1d68
    sead::DelegateEvent<ksys::gdt::Manager::ResetEvent*>::Slot mResetSlot2;           // 0x1dd8
    sead::DelegateR<SaveSystem, bool> mDelegate1e48;                                  // 0x1e48

    sead::FixedSafeString<32> mStr1e68;           // 0x1e68
    sead::FixedSafeString<64> mDemoSaveFileName;  // 0x1ea0
};
KSYS_CHECK_SIZE_NX150(SaveSystem, 0x1ef8);

}  // namespace uking
