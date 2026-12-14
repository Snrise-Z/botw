/**
 * @file FsSoundArchive.h
 * @brief Sound archive backed by a file on the filesystem.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/atk.h>

#include <nn/atk/detail/SoundArchiveFile.h>

namespace nn {
namespace atk {

class FsSoundArchive : public SoundArchive {
public:
    FsSoundArchive();
    ~FsSoundArchive();

    bool Open(const char* path);
    bool LoadHeader(void* buffer, u64 size);
    void Close();

    /// Header of the sound archive file that backs this archive.
    detail::SoundArchiveFile::FileHeader& getFileHeader() { return mFileHeader; }

private:
    u8 _pad[0x2a0];                                    // up to the sound archive file header
    detail::SoundArchiveFile::FileHeader mFileHeader;  // 0x2a0
    u8 _rest[0x618 - 0x2a0 - sizeof(detail::SoundArchiveFile::FileHeader)];
};

static_assert(sizeof(FsSoundArchive) == 0x618, "nn::atk::FsSoundArchive size mismatch");

}  // namespace atk
}  // namespace nn
