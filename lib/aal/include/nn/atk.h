/**
 * @file atk.h
 * @brief Entry point of the NintendoWare audio library.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {

class SoundArchive {
public:
    /// Player information read out of the sound archive's player info block.
    struct SoundArchivePlayerInfo {
        s32 mSequenceSoundCount;           // 0x00
        s32 mSequenceSoundTrackCount;      // 0x04
        s32 mStreamSoundCount;             // 0x08
        s32 mStreamSoundTrackCount;        // 0x0c
        s32 mStreamChannelCount;           // 0x10
        s32 mWaveSoundCount;               // 0x14
        s32 mWaveSoundTrackCount;          // 0x18
        s32 mStreamBufferTimes;            // 0x1c
        bool mIsAdvancedWaveSoundEnabled;  // 0x20
    };

    struct SequenceSoundInfo;

    SoundArchive();
    virtual ~SoundArchive();

    const char* GetItemLabel(u32 id) const;
    u32 GetItemId(const char* label) const;

    /// Reads the player information out of the archive. Returns whether it could be read.
    bool ReadSoundArchivePlayerInfo(SoundArchivePlayerInfo*) const;

    /// Whether the archive has been opened and can be used.
    bool IsAvailable() const;
};

class SoundActor  // Inherits SoundStartable, size: 0x7C
{
public:
    virtual ~SoundActor();
    u8 data[0x7C - 0x4];
};

}  // namespace atk
}  // namespace nn
