#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::mii {
class UMii;
}

namespace ksys::snd {

/// Holds the sound data for an actor's NPC voice (UMii): the name of the bars file that contains
/// the voice, the resource handle for that file and the state of the voice's load.
/// The class has not been decompiled yet (its constructor is at 0x71012cd2a4 and it is registered
/// with the sound resource manager); only the parts that ksys::xlink::ActorEffects needs are
/// modelled, and the names are derived from how the class is used.
class ActorVoice {
public:
    ActorVoice();
    virtual ~ActorVoice();

    /// Sets up the voice for the actor model @a umii.
    void init(sead::Heap* heap, ksys::mii::UMii* umii);

    /// Cancels the pending load of the voice's bars file and resets the voice's load state.
    void cancelLoad();

    /// Returns the resource handle of the voice's bars file.
    const res::Handle& getHandle() const { return mHandle; }

private:
    /// 0 = idle, 1 = the voice asset can be emitted, 2 = the actor model has no voice.
    s32 mState{};  // 0x08
    /// "NV_<UMii name>", the name of the bars file that holds the actor's voice.
    sead::FixedSafeString<64> mBarsName;  // 0x10
    /// The name of the voice asset that is emitted on the actor's SLink user instance.
    sead::FixedSafeString<64> mVoiceAssetName;  // 0x68
    res::Handle mHandle;                        // 0xc0
    /// Voice parameters that the decompiled code does not need.
    u8 _110[0x10];                           // 0x110
    sead::CriticalSection mCriticalSection;  // 0x120
};
KSYS_CHECK_SIZE_NX150(ActorVoice, 0x160);

}  // namespace ksys::snd
