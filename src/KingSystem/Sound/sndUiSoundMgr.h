#pragma once

#include <aal/Handle.h>
#include <aal/TimedFader.h>
#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2HandleSLink.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/DebugMessage.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class UiSoundMgr {
public:
    UiSoundMgr();
    virtual ~UiSoundMgr();

    void init(sead::Heap* heap);
    void finalize();

    /// Emits the sound for the given sound name and stores the resulting handle in @p out.
    bool playSound(const sead::SafeString& name, xlink2::HandleSLink* out);

    /// Emits the "get item" sound for the given sound name.
    bool emitGetItemSound(const sead::SafeString& name);

    /// Plays the normal heart-up sound, choosing its handle based on @a is_demo.
    bool emitHeartUpSound(const s32& is_demo);
    /// Plays the extra-heart-up sound, choosing its handle based on @a is_demo.
    bool emitExtraHeartUpSound(const s32& is_demo);
    /// Stops the heart-up sound, choosing its handle based on @a is_demo.
    bool stopHeartUpSound(const s32& is_demo);

private:
    act::BaseProcHandle mProcHandle;                          // 0x08
    act::BaseProc* mProc = nullptr;                           // 0x18
    xlink2::UserInstanceSLink* mUserInstanceSLink = nullptr;  // 0x20
    xlink2::HandleSLink mHeartUpHandle;                       // 0x28
    xlink2::HandleSLink mExtraHeartUpHandle;                  // 0x38
    aal::Handle mSoundHandle;                                 // 0x48
    aal::TimedFader mFader;                                   // 0x58
    u8 mFlags = 0;                                            // 0x80
    u32 _84 = 0;                                              // 0x84
    DebugMessage mDebugMessage{"UiSoundMgr"};                 // 0x88
    u8 _118[0x10]{};                                          // 0x118
};
KSYS_CHECK_SIZE_NX150(UiSoundMgr, 0x128);

}  // namespace ksys::snd
