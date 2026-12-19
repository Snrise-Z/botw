#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"
#include "aal/AssetInfo.h"
#include "aal/SoundParam.h"
#include "aal/SoundSource.h"
#include "aal/SpatialSetting.h"
#include "aal/StartResult.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class ActiveSoundLimiter;
class Arbiter;
class Handle;
class IAssetInfoReadable;

/// A sound emitter. Only the members and methods used by decompiled code are modelled.
class Emitter : public sead::hostio::Node {
public:
    Emitter();
    virtual ~Emitter();

    static s32 getRequiredMemSize();

    bool initialize(const sead::SafeStringBase<char>& name, sead::Heap* heap);
    void finalize();
    void calc();
    Handle emit(const AssetInfo& info, SoundSource::SetupInfo* setupInfo, StartResult* result);
    void stop(f32 fade_out_time);
    bool isActive() const;
    void removeSoundSource(SoundSource* source);

    static bool searchAssetInfo(AssetInfo* info, IAssetInfoReadable* reader,
                                const sead::SafeStringBase<char>& name, bool flag);

    void setDebugSolo(bool enabled);
    void setDebugMute(bool enabled);
    bool isDebugMuted() const;

    SpatialSetting& getSpatialSetting() { return mSpatialSetting; }

private:
    friend class Arbiter;
    friend class SoundSource;
    friend class SoundSourceUnifierTarget;

    void disconnectAllSoundSource_();

    enum DebugFlag : u8 {
        DebugFlag_Solo = 1 << 0,
        DebugFlag_Mute = 1 << 1,
    };

    bool mInitialized;                                // 0x08
    SoundParam mDefaultParam;                         // 0x10
    sead::OffsetList<SoundSource>* mSoundSourceList;  // 0x50
    sead::CriticalSection mSoundSourceLock;           // 0x58
    u8* mActiveSoundLimiterBuffer;                    // 0x98
    ActiveSoundLimiter* mActiveSoundLimiter;          // 0xa0
    SpatialSetting mSpatialSetting;                   // 0xa8
    u8 mDebugParam[0x14];                             // 0x128
    u8 mDebugFlags;                                   // 0x13c
    sead::SafeStringBase<char>* mName;                // 0x140
};
KSYS_CHECK_SIZE_NX150(Emitter, 0x148);

}  // namespace aal
