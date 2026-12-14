/**
 * @file SoundArchivePlayer.h
 * @brief Basic sound player from a sound archive.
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
        bool mIsAdvancedWaveSoundEnabled;           // 0x40
        u8 _41[7];                                  // 0x41
        u64 _48;                                    // 0x48
        u64 _50;                                    // 0x50
        u64 _58;                                    // 0x58
        u64 _60;                                    // 0x60
    };

    SoundArchivePlayer();

    virtual ~SoundArchivePlayer();

    bool IsAvailable() const;
    void Finalize();
    void StopAllSound(s32, bool);
    void DisposeInstances();

    const SoundArchive* GetSoundArchive() const;

    void Update();

    static u64 GetRequiredMemSize(const SoundArchive* archive);
    u64 GetRequiredStreamBufferSize(const SoundArchive* archive) const;
    s32 GetRequiredStreamBufferTimes(const SoundArchive* archive) const;
    void Initialize(const InitializeParam& param);

    s32 mNumSoundSource;      // 0x280
    bool mNumSoundSourceSet;  // 0x2b9

private:
    u8 _08[0x280 - 0x08];    // 0x08
    u8 _284[0x2b9 - 0x284];  // 0x284
    u8 _2ba[0x2c0 - 0x2ba];  // 0x2ba
};

static_assert(sizeof(SoundArchivePlayer) == 0x2c0, "nn::atk::SoundArchivePlayer size mismatch");

}  // namespace atk
}  // namespace nn
