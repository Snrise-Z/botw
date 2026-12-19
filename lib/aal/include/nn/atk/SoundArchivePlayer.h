/**
 * @file SoundArchivePlayer.h
 * @brief Basic sound player from a sound archive.
 *
 * The nnware library declaration only contains the query entry points, so the game's audio library
 * owns the full declaration with the initialization parameters used by aal::SDKFoundation here.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {

class SoundArchive;
class SoundDataManager;

class SoundArchivePlayer {
public:
    /// Buffers and archive used to initialize the player.
    struct InitializeParam {
        const SoundArchive* mSoundArchive;          // 0x00
        const SoundDataManager* mSoundDataManager;  // 0x08
        void* mMemory;                              // 0x10
        u64 mMemorySize;                            // 0x18
        void* mStreamBuffer;                        // 0x20
        u64 mStreamBufferSize;                      // 0x28
        void* mStreamCache;                         // 0x30
        u64 mStreamCacheSize;                       // 0x38
        /// When true the stream sound instance memory is carved out of mMemory. Otherwise the
        /// explicit mStreamInstanceMemory and mStreamInstanceMemorySize are used.
        bool mIsStreamInstanceMemoryAutoAllocated;  // 0x40
        u8 _41[7];                                  // 0x41
        void* mStreamInstanceMemory;                // 0x48
        u64 mStreamInstanceMemorySize;              // 0x50
        u64 mUserParamSize;                         // 0x58
        s32 mAddonSoundArchiveCount;                // 0x60
        u8 _64[4];                                  // 0x64
    };

    SoundArchivePlayer();

    virtual ~SoundArchivePlayer();

    bool IsAvailable() const;
    void Finalize();
    void StopAllSound(s32, bool);
    void DisposeInstances();

    const SoundArchive* GetSoundArchive() const;

    /// Advances the sound player by one frame.
    void Update();

    /// Size of the memory buffer Initialize() requires for the given archive.
    static u64 GetRequiredMemSize(const SoundArchive* archive);
    u64 GetRequiredStreamBufferSize(const SoundArchive* archive) const;
    s32 GetRequiredStreamBufferTimes(const SoundArchive* archive) const;
    /// Sets up the player on the buffers of the given parameters.
    bool Initialize(const InitializeParam& param);

private:
    u8 _08[0x280 - 0x08];  // 0x08

public:
    /// Number of sound sources of the player, only settable before initialization.
    s32 mNumSoundSource;  // 0x280

private:
    u8 _284[0x2b9 - 0x284];  // 0x284

public:
    /// Whether Initialize() has run successfully.
    bool mIsInitialized;  // 0x2b9

private:
    u8 _2ba[0x2c0 - 0x2ba];  // 0x2ba
};

static_assert(sizeof(SoundArchivePlayer) == 0x2c0, "nn::atk::SoundArchivePlayer size mismatch");

}  // namespace atk
}  // namespace nn
