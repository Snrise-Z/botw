/**
 * @file FsSoundArchive.h
 * @brief Sound archive backed by a file on the filesystem.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/SoundArchive.h>

#include <nn/atk/detail/SoundArchiveFile.h>

namespace nn {
namespace atk {

/// Sound archive that reads its data out of a file on the filesystem.
class FsSoundArchive : public SoundArchive {
public:
    FsSoundArchive();
    ~FsSoundArchive() override;

    /// Opens the archive file at the given path and reads its header.
    bool Open(const char* path);
    /// Loads the archive header into the given buffer.
    bool LoadHeader(void* buffer, u64 size);
    /// Loads the label string data into the given buffer.
    bool LoadLabelStringData(void* buffer, u64 size);
    void Close();

    const void* detail_GetFileAddress([[maybe_unused]] u32 id) const override { return nullptr; }
    u64 detail_GetRequiredStreamBufferSize() const override { return 8; }
    void FileAccessBegin() const override;
    void FileAccessEnd() const override;
    void* OpenStream(void* buffer, u64 bufferSize, s64 offset, u64 size) const override;
    void* OpenExtStream(void* buffer, u64 bufferSize, const char* path, void* extBuffer,
                        u64 extSize) const override;

    /// Header of the sound archive file that backs this archive.
    detail::SoundArchiveFile::FileHeader& getFileHeader() { return mFileHeader; }

    /// Enables thread-safe file access: FileAccessBegin() and FileAccessEnd() then open the
    /// archive's file stream on demand and guard it with an internal mutex.
    void enableThreadSafeFileAccess() { mIsFileAccessThreadSafe = true; }

private:
    // Header of the sound archive file, at the start of the archive file reader.
    detail::SoundArchiveFile::FileHeader mFileHeader;  // 0x2a0
    u8 _2b0[0xc0];                                     // 0x2b0
    bool mIsStreamOpen;                                // 0x370
    bool mIsFileAccessThreadSafe;                      // 0x371
    u8 _372[2];                                        // 0x372
    // Number of file accesses that currently keep the file stream open.
    s32 mOpenCount;         // 0x374
    char mFilePath[0x27f];  // 0x378
    u8 _5f7[1];             // 0x5f7
    u8 _5f8[0x20];          // 0x5f8
};

static_assert(sizeof(FsSoundArchive) == 0x618, "nn::atk::FsSoundArchive size mismatch");

}  // namespace atk
}  // namespace nn
