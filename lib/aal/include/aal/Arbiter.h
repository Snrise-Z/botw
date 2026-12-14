#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class Emitter;
class ISpatialCalculatorFactory;
class SoundSource;
class SpatialCalculatorPool;
class SpatialPlayingParamPool;

/// Owns the sound sources and emitters of the audio library and drives their update.
class Arbiter : public sead::hostio::Node {
public:
    struct InitializeArg {
        s32 numSoundSource;                                   // 0x00
        s32 numSpatialCalculator;                             // 0x04
        ISpatialCalculatorFactory* spatialCalculatorFactory;  // 0x08
        s32 numSpatialPlayingParam;                           // 0x10
    };

    /// Notified when an emitter is allocated or freed.
    class IEmitterAllocateCallback {
    public:
        virtual ~IEmitterAllocateCallback() = default;

        virtual void onAllocate(sead::Heap* heap, Emitter* emitter,
                                const sead::SafeStringBase<char>& name) = 0;
        virtual void onFree(Emitter* emitter) = 0;
    };

    Arbiter();
    ~Arbiter();

    void initialize(const InitializeArg& arg, sead::Heap* heap);
    void finalize();
    void calc();

    /// Frame counter that is advanced once per calc.
    u32 getFrame() const { return mCalcCount; }

    SoundSource* allocSoundSource();
    void freeSoundSource(SoundSource* source);

    Emitter* allocEmitter(sead::Heap* heap, const sead::SafeStringBase<char>& name);
    void freeEmitter(Emitter* emitter);
    static s32 getRequireEmitterCreateHeap(s32 num);

    void stopAllSound();
    void execOnDestroyWaveAsset(u64 assetId, u64 waveId, bool unknown1, bool unknown2);
    void detachGroupFromSoundSourceAll();

    void dumpActiveSoundSource() const;
    void setEmitterAllocateCallback(IEmitterAllocateCallback* callback);

    void appendToActiveEmitterList(Emitter* emitter);
    void removeFromActiveEmitterList(Emitter* emitter);

private:
    friend class SoundSource;

    u32 mCalcCount;                                         // 0x08
    sead::OffsetList<Emitter> mActiveEmitterList;           // 0x10
    sead::Heap* mEmitterHeap;                               // 0x28
    s32 mSoundSourceIdCounter;                              // 0x30
    sead::PtrArray<SoundSource> mSoundSourceArray;          // 0x38
    s32 mSoundSourceSearchHint;                             // 0x48
    sead::OffsetList<SoundSource> mActiveSoundSourceList;   // 0x50
    SpatialCalculatorPool* mSpatialCalculatorPool;          // 0x68
    SpatialPlayingParamPool* mSpatialPlayingParamPool;      // 0x70
    sead::CriticalSection mEmitterListCriticalSection;      // 0x78
    sead::CriticalSection mSoundSourcePoolCriticalSection;  // 0xb8
    sead::CriticalSection mSoundSourceCriticalSection;      // 0xf8
    IEmitterAllocateCallback* mEmitterAllocateCallback;     // 0x138
    u8* mWorkBuffer;                                        // 0x140
    s32 mEmitterCount;                                      // 0x148
    u32 _14c;                                               // 0x14c
    u32 _150;                                               // 0x150
    u32 mDebugFlags;                                        // 0x154
    f32 mMinDistance;                                       // 0x158
    f32 mMaxDistance;                                       // 0x15c
    u8* mTextBuffer;                                        // 0x160
    sead::SafeStringBase<char>* mDebugSoloName;             // 0x168
    sead::SafeStringBase<char>* mDebugMuteName;             // 0x170
    sead::SafeStringBase<char>* mDebugFilterName;           // 0x178
    bool _180;                                              // 0x180
    u8 _181[7];
    u64 _188;   // 0x188
    u32 _190;   // 0x190
    bool _194;  // 0x194
    u8 _195[3];
};

KSYS_CHECK_SIZE_NX150(Arbiter, 0x198);

}  // namespace aal
