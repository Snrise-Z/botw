#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

#include <nn/atk/atk_SoundArchivePlayer.h>
#include <nn/atk/atk_SoundDataManager.h>

#include "KingSystem/Utils/Types.h"

#include "aal/DeviceType.h"
#include "aal/MemoryPool.h"

#include <nn/atk/FsSoundArchive.h>
#include <nn/atk/SoundHeap.h>

namespace sead {
class Heap;
}

namespace aal {

class OutputMode;

/// Owns the nn::atk sound system that the audio library runs on.
class SDKFoundation : public sead::hostio::Node {
public:
    /// Parameters used to initialise the sound system.
    struct InitializeArg {
        u32 mNumChannels;           // 0x00
        u32 _04;                    // 0x04
        u64 mSoundHeapSize;         // 0x08
        u64 mStreamHeapSize;        // 0x10
        s32 mHeapMode;              // 0x18
        s32 _1c;                    // 0x1c
        u64 mConeHeapSize;          // 0x20
        f32 mMemorySizeRate;        // 0x28
        s32 _2c;                    // 0x2c
        u64 mStreamCacheSize;       // 0x30
        s32 mNumSoundSource;        // 0x38
        s32 _3c;                    // 0x3c
        sead::Heap* mHeapOverride;  // 0x40
        const char* mArchivePath;   // 0x48
        u64 mSoundHeapBufferSize;   // 0x50
        s32 mSoundPlayerCount;      // 0x58
        s32 mSampleRate;            // 0x5c
        s32 mWorkerCount;           // 0x60
        s32 mStreamReadCacheSize;   // 0x64

        InitializeArg();
    };

    SDKFoundation();
    ~SDKFoundation();

    void initialize(const InitializeArg& arg, sead::Heap* heap);
    void finalize();
    void calc();

    void setOutputMode(OutputMode mode, DeviceType device);
    void setTVOutputVolume(f32 volume);
    void setBuildInSpeakerOutputVolume(f32 volume);
    void setStereoJackOutputVolume(f32 volume);

private:
    bool mInitialized = false;    // 0x08
    u8 _09[7];                    // 0x09
    sead::Heap* mHeap = nullptr;  // 0x10
    InitializeArg mArg;           // 0x18

    nn::atk::SoundDataManager mSoundDataManager;      // 0x80
    nn::atk::FsSoundArchive mFsSoundArchive;          // 0x2c0
    nn::atk::SoundArchivePlayer mSoundArchivePlayer;  // 0x8d8
    nn::atk::SoundHeap mSoundHeap;                    // 0xb98

    u8* mSoundSystemMemory = nullptr;         // 0xbd8
    u8* _be0 = nullptr;                       // 0xbe0
    u8* _be8 = nullptr;                       // 0xbe8
    u8* _bf0 = nullptr;                       // 0xbf0
    u8* mSoundArchiveHeader = nullptr;        // 0xbf8
    u8* _c00 = nullptr;                       // 0xc00
    u8* mSoundDataManagerMemory = nullptr;    // 0xc08
    u8* _c10 = nullptr;                       // 0xc10
    u8* mSoundArchivePlayerMemory = nullptr;  // 0xc18
    u8* _c20 = nullptr;                       // 0xc20
    u8* mStreamBuffer = nullptr;              // 0xc28
    u8* _c30 = nullptr;                       // 0xc30
    u8* mStreamCache = nullptr;               // 0xc38
    u64 mStreamCacheSize = 0;                 // 0xc40
    u8* mSoundHeapMemory = nullptr;           // 0xc48
    u8* _c50 = nullptr;                       // 0xc50

    MemoryPool mMemoryPool;  // 0xc58
};
KSYS_CHECK_SIZE_NX150(SDKFoundation, 0xcc0);

static_assert(sizeof(SDKFoundation::InitializeArg) == 0x68,
              "aal::SDKFoundation::InitializeArg size mismatch");

}  // namespace aal
