/**
 * @file atk.h
 * @brief Sound archive and sound actor definitions.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {

namespace detail {
class SoundArchiveFileReader;
}

/// Base class of the sound archives that the sound system plays sounds from.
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

    /// Whether a sound archive file has been opened.
    bool IsAvailable() const;

    void Initialize(detail::SoundArchiveFileReader* fileReader);
    void Finalize();

    const char* GetItemLabel(u32 id) const;
    u32 GetItemId(const char* label) const;

    /// Reads the player information out of the archive. Returns whether it could be read.
    bool ReadSoundArchivePlayerInfo(SoundArchivePlayerInfo*) const;

    /// Address of the file with the given id; null if the files are not loaded into memory.
    virtual const void* detail_GetFileAddress(u32 id) const = 0;

    /// Size of the buffer that OpenStream() expects to be passed.
    virtual u64 detail_GetRequiredStreamBufferSize() const = 0;

    /// Hooks called by the sound system around every file access.
    virtual void FileAccessBegin() const {}
    virtual void FileAccessEnd() const {}

    /// Whether this is an add-on archive rather than a regular sound archive.
    virtual bool IsAddon() const { return false; }

    /// Opens a stream that reads the file with the given offset and size.
    virtual void* OpenStream(void* buffer, u64 bufferSize, s64 offset, u64 size) const = 0;

    /// Opens a stream for a file that is stored outside of the archive.
    virtual void* OpenExtStream(void* buffer, u64 bufferSize, const char* path, void* extBuffer,
                                u64 extSize) const = 0;

private:
    detail::SoundArchiveFileReader* mFileReader;  // 0x08
    u8 _10[0x288];                                // 0x10
    s32 mFileBlockOffset;                         // 0x298
    u8 _29c[4];                                   // 0x29c
};

static_assert(sizeof(SoundArchive) == 0x2a0, "nn::atk::SoundArchive size mismatch");

class SoundActor  // Inherits SoundStartable, size: 0x7C
{
public:
    virtual ~SoundActor();
    u8 data[0x7C - 0x4];
};

}  // namespace atk
}  // namespace nn
