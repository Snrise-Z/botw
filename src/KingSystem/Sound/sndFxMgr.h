#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Sound/sndSoundReverbAreaMgr.h"
#include "KingSystem/Utils/Types.h"
#include "aal/Fx.h"

namespace ksys::snd {

/// A single reverb preset loaded from the Fx settings. Stored in the FxMgr's temporary
/// resource list while a stage is being loaded.
class FxMgrResourceLoadTmp {
public:
    sead::SafeString mName;                        // 0x00
    aal::FxReverbI3DL2ExpParamSetter mParamSetter;  // 0x10
};
KSYS_CHECK_SIZE_NX150(FxMgrResourceLoadTmp, 0x58);

/// Manages the reverb and delay effects used by the sound system.
class FxMgr {
public:
    FxMgr();
    virtual ~FxMgr();

    void init(sead::Heap* heap);

private:
    FxMgrResourceLoadTmp* findResourceLoadTmp(const sead::SafeString& name);
    void loadFxPresets(sead::Heap* heap);

    aal::FxReverbI3DL2* mReverb0;                              // 0x08
    aal::FxReverbI3DL2* mReverb1;                              // 0x10
    aal::FxReverbI3DL2ExpParamSetter* mReverbParamSetter;      // 0x18
    sead::ObjList<FxMgrResourceLoadTmp> mResourceLoadTmpList;  // 0x20
    SoundReverbAreaMgr* mReverbAreaMgr;                        // 0x50
    f32 mEnvFxSend;                                            // 0x58
    f32 mEnvFxReturn;                                          // 0x5c
    f32 _60;                                                   // 0x60
    bool mIsDungeon;                                           // 0x64
    aal::FxDelay* mDelay0;                                     // 0x68
    aal::FxDelay* mDelay1;                                     // 0x70
    aal::FxDelayParamSetter mDelayParamSetter;                 // 0x78
    s32 _98;                                                   // 0x98
    s32 _9c;                                                   // 0x9c
    s32 _a0;                                                   // 0xa0
    s32 _a4;                                                   // 0xa4
    s32 _a8;                                                   // 0xa8
    u8 _ac;                                                    // 0xac
    s32 _b0;                                                   // 0xb0
    u16 _b4;                                                   // 0xb4
    u8 _b6;                                                    // 0xb6
    s32 _b8;                                                   // 0xb8
    f32 _bc;                                                   // 0xbc
    f32 _c0;                                                   // 0xc0
    s32 _c4;                                                   // 0xc4
    f32 _c8;                                                   // 0xc8
    f32 _cc;                                                   // 0xcc
    u8 _d0;                                                    // 0xd0
};
KSYS_CHECK_SIZE_NX150(FxMgr, 0xd8);

}  // namespace ksys::snd
