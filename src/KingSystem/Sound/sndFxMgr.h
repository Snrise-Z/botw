#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Sound/sndFxMgrResourceLoadTmp.h"
#include "KingSystem/Sound/sndSoundReverbAreaMgr.h"
#include "KingSystem/Utils/Types.h"
#include "aal/FxDelay.h"
#include "aal/FxDelayParamSetter.h"
#include "aal/FxReverbI3DL2.h"

namespace sead {
class DirectResource;
}

namespace ksys::snd {

/// Manages the reverb and delay effects used by the sound system.
class FxMgr {
public:
    FxMgr();
    virtual ~FxMgr();

    void init(sead::Heap* heap);

    aal::FxReverbI3DL2* mReverb0;                              // 0x08
    aal::FxReverbI3DL2* mReverb1;                              // 0x10
    aal::FxReverbI3DL2ExpParamSetter* mReverbParamSetter;      // 0x18
    sead::ObjList<FxMgrResourceLoadTmp> mResourceLoadTmpList;  // 0x20
    SoundReverbAreaMgr* mReverbAreaMgr;                        // 0x50
    f32 mEnvFxSend;                                            // 0x58
    f32 mEnvFxReturn;                                          // 0x5c
    /// Extra environment send applied while a dungeon is loaded and the map is not AocField.
    f32 mDungeonEnvFxSend;                      // 0x60
    bool mIsDungeon;                            // 0x64
    aal::FxDelay* mDelay0;                      // 0x68
    aal::FxDelay* mDelay1;                      // 0x70
    aal::FxDelayParamSetter mDelayParamSetter;  // 0x78
    /// Set once the initial reverb/delay state has been applied.
    s32 mInitialized;  // 0x98
    /// Whether the aux bus data ctrl should be (re)connected on the next update.
    s32 mEnableAuxBus;  // 0x9c
    /// State of the aux bus/reverb transition (0 idle, 1 fade, 2 wait, 3 connect).
    s32 mState;  // 0xa0
    /// Fade time passed to the FX objects' stop() when the aux bus transition is active.
    f32 mStopFadeTime;  // 0xa4
    /// Index into the per-area reverb adjustment table (see FxMgr::calc).
    s32 mReverbAreaType;  // 0xa8
    /// Set while the current map type is "AocField".
    u8 mIsAocField;  // 0xac
    /// Extra environment send applied while a dungeon is loaded on AocField.
    f32 mAocFieldEnvFxSend;  // 0xb0
    /// Low byte: current map name is "FinalTrial"; high byte is derived from the stage flags.
    u16 mFinalTrialFlags;  // 0xb4
    /// Set while the current map is the "Dungeon123" CDungeon.
    u8 mIsCDungeon;  // 0xb6
    /// Index of the currently selected reverb preset in the loaded resource list.
    s32 mReverbPresetIndex;  // 0xb8
    /// Fade parameters used by the reverb transition (unused by decompiled code).
    f32 mFadeInRate;   // 0xbc
    f32 mFadeOutRate;  // 0xc0
    s32 mFadeEnabled;  // 0xc4
    f32 mFadeInTime;   // 0xc8
    f32 mFadeOutTime;  // 0xcc
    u8 mFadeState;     // 0xd0

private:
    FxMgrResourceLoadTmp* findResourceLoadTmp(const sead::SafeString& name);
    void loadFxPresets(sead::Heap* heap);
    bool loadFxPreset(FxMgrResourceLoadTmp* preset, sead::Heap* heap);
    sead::DirectResource* loadFxResource(const sead::SafeString& path, sead::Heap* heap);
};
KSYS_CHECK_SIZE_NX150(FxMgr, 0xd8);

}  // namespace ksys::snd
