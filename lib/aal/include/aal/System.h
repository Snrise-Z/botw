#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include <aal/LoopAssetListReader.h>

namespace sead {
class Heap;
class AudioMgr;
class AudioSystem;
class AudioResourceLoader;
class AudioPlayer;
class AudioSubsetBase;
class Camera;
class DrawContext;
class Projection;
class Viewport;
}  // namespace sead

namespace aal {

class Arbiter;
class AttenuationMgr;
class AudioFrameProcessMgr;
class BiquadFilterPreset;
class DebugMessageMgr;
class DevAssetManager;
class FinalFxMgr;
class GroupMgr;
class ListenerMgr;
class MemoryPoolManager;
class Meter;
class SDKFoundation;
class Settings;
class ShapeMgr;
class SoundSourceUnifier;
class SpeakerBalanceUnifierMgr;
class VolumeViewer;
class WorkerThread;

/// Provides access to the global subsystems of the audio library.
class System : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(System)

public:
// The original argument struct is packed to 4 bytes: it holds 64-bit values at 4-byte-aligned
// offsets (e.g. the two fields at 0xac and 0xb4).
#pragma pack(push, 4)
    struct InitializeArg {
        sead::Heap* mHeap;                                 // 0x00
        void* _08;                                         // 0x08
        s32 mNumSoundSource;                               // 0x10
        s32 mEmitterHeapMode;                              // 0x14
        s32 mEmitterHeapNum;                               // 0x18
        u32 mEmitterHeapSize;                              // 0x1c
        s32 mListenerNumMax;                               // 0x20
        s32 _24;                                           // 0x24
        const void* mShapeData;                            // 0x28
        s32 _30;                                           // 0x30
        s32 _34;                                           // 0x34
        s32 _38;                                           // 0x38
        s32 mConeNum;                                      // 0x3c
        s32 mArbiterNumSoundSource;                        // 0x40
        s32 mArbiterNumSpatialCalculator;                  // 0x44
        void* mArbiterSpatialCalculatorFactory;            // 0x48
        void* _50;                                         // 0x50
        void* _58;                                         // 0x58
        s32 _60;                                           // 0x60
        s32 _64;                                           // 0x64
        const void* mGroupData;                            // 0x68
        bool mUseWorkerThread;                             // 0x70
        u8 _71[3];                                         // 0x71
        s32 mWorkerAffinity;                               // 0x74
        s32 _78;                                           // 0x78
        s32 mWorkerCount;                                  // 0x7c
        s32 mWorkerPriority;                               // 0x80
        s32 _84;                                           // 0x84
        s32 _88;                                           // 0x88
        s32 _8c;                                           // 0x8c
        s32 mSampleRate;                                   // 0x90
        s32 _94;                                           // 0x94
        s32 _98;                                           // 0x98
        bool _9c;                                          // 0x9c
        u8 _9d[3];                                         // 0x9d
        s32 _a0;                                           // 0xa0
        s32 _a4;                                           // 0xa4
        s32 _a8;                                           // 0xa8
        void* _ac;                                         // 0xac
        void* _b4;                                         // 0xb4
        s32 _bc;                                           // 0xbc
        u64 _c0;                                           // 0xc0
        s32 _c8;                                           // 0xc8
        s32 _cc;                                           // 0xcc
        u64 _d0;                                           // 0xd0
        void* _d8;                                         // 0xd8
        bool _e0;                                          // 0xe0
        u8 _e1[7];                                         // 0xe1
        void* _e8;                                         // 0xe8
        f32 mStreamBufferSizeRate;                         // 0xf0
        s32 mStreamReadCacheSize;                          // 0xf4
        s32 _f8;                                           // 0xf8
        s32 _fc;                                           // 0xfc
        void* _100;                                        // 0x100
        void* _108;                                        // 0x108
        s32 _110;                                          // 0x110
        bool _114;                                         // 0x114
        u8 _115[3];                                        // 0x115
        s32 _118;                                          // 0x118
        u16 _11c;                                          // 0x11c
        u8 _11e[2];                                        // 0x11e
        s32 _120;                                          // 0x120
        bool mSkipSDKFoundation;                           // 0x124
        u8 _125[3];                                        // 0x125
        sead::OffsetList<sead::AudioSubsetBase> mSubsets;  // 0x128
        u16 _140;                                          // 0x140
        bool _142;                                         // 0x142
        u8 _143;                                           // 0x143
        f32 _144;                                          // 0x144
        s32 _148;                                          // 0x148

        InitializeArg();
    };
#pragma pack(pop)

    friend class SystemAccessor;
    friend class Meter;

    System() = default;
    ~System() { finalize(); }

    void initialize(InitializeArg& arg);
    void finalize();
    void preCalc();
    void calc(s32 num_frames);

    LoopAssetListReader* getLoopAssetListReader() const;
    void setLoopAssetListReader(LoopAssetListReader& reader);
    const char* getAssetPath() const { return mAssetPath; }

    Arbiter* getArbiter() const { return mArbiter; }
    WorkerThread* getWorkerThread() const { return mWorkerThread; }
    AudioFrameProcessMgr* getAudioFrameProcessMgr() const { return mAudioFrameProcessMgr; }
    MemoryPoolManager* getMemoryPoolManager() const { return mMemoryPoolManager; }
    bool isEnabled() const { return mEnabled; }
    bool isDebugMode() const { return mIsDebugMode; }

    /// Heap used as the parent for temporary audio heaps.
    sead::Heap* getHeap() const { return mHeap; }

    SDKFoundation* getSDKFoundation() const { return mSDKFoundation; }

    Settings* getSettings() const { return mSettings; }

    /// sead's audio manager, through which the audio system is driven when it is present.
    sead::AudioMgr* getAudioMgr() const { return mAudioMgr; }

    BiquadFilterPreset* getBiquadFilterPreset() const { return mBiquadFilterPreset; }

    void drawInformation3D(sead::DrawContext* context, const sead::Camera& camera,
                           const sead::Projection& projection,
                           const sead::Viewport& viewport) const;

private:
    bool mEnabled = true;                                           // 0x28
    bool mInitialized = false;                                      // 0x29
    u8 _2a[6];                                                      // 0x2a
    Arbiter* mArbiter = nullptr;                                    // 0x30
    Settings* mSettings = nullptr;                                  // 0x38
    GroupMgr* mGroupMgr = nullptr;                                  // 0x40
    ListenerMgr* mListenerMgr = nullptr;                            // 0x48
    AttenuationMgr* mAttenuationMgr = nullptr;                      // 0x50
    ShapeMgr* mShapeMgr = nullptr;                                  // 0x58
    SpeakerBalanceUnifierMgr* mSpeakerBalanceUnifierMgr = nullptr;  // 0x60
    SoundSourceUnifier* mSoundSourceUnifier = nullptr;              // 0x68
    FinalFxMgr* mFinalFxMgr = nullptr;                              // 0x70
    WorkerThread* mLowPrioWorkerThread = nullptr;                   // 0x78
    AudioFrameProcessMgr* mAudioFrameProcessMgr = nullptr;          // 0x80
    SDKFoundation* mSDKFoundation = nullptr;                        // 0x88
    BiquadFilterPreset* mBiquadFilterPreset;                        // 0x90
    MemoryPoolManager* mMemoryPoolManager = nullptr;                // 0x98
    const char* mAssetPath = nullptr;                               // 0xa0
    bool mIsDebugMode = true;                                       // 0xa8
    bool _a9 = false;                                               // 0xa9
    u8 _aa[2];                                                      // 0xaa
    s32 mWorkerAffinity = 0;                                        // 0xac
    WorkerThread* mWorkerThread = nullptr;                          // 0xb0
    void* _b8 = nullptr;                                            // 0xb8
    sead::SafeStringBase<char> mArchiveName{""};                    // 0xc0
    DevAssetManager* mDevAssetManager = nullptr;                    // 0xd0
    DebugMessageMgr* mDebugMessageMgr = nullptr;                    // 0xd8
    void* _e0 = nullptr;                                            // 0xe0
    sead::Heap* mHeap = nullptr;                                    // 0xe8
    VolumeViewer* mVolumeViewer = nullptr;                          // 0xf0
    void* _f8 = nullptr;                                            // 0xf8
    LoopAssetListReader mLoopAssetListReader{nullptr};              // 0x100
    sead::AudioMgr* mAudioMgr = nullptr;                            // 0x108
    sead::AudioSystem* mAudioSystem = nullptr;                      // 0x110
    sead::AudioResourceLoader* mResourceLoader = nullptr;           // 0x118
    sead::AudioSystem* mAudioSystemOverride = nullptr;              // 0x120
    sead::AudioResourceLoader* mResourceLoaderOverride = nullptr;   // 0x128
    sead::AudioPlayer* mPlayer = nullptr;                           // 0x130
    void* _138 = nullptr;                                           // 0x138
    void* _140 = nullptr;                                           // 0x140
    void* _148 = nullptr;                                           // 0x148
    void* _150 = nullptr;                                           // 0x150
};
static_assert(sizeof(System) == 0x158, "aal::System size mismatch");

}  // namespace aal
