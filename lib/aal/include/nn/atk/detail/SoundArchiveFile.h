/**
 * @file SoundArchiveFile.h
 * @brief Sound archive file reader.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {
namespace detail {

class SoundArchiveFile {
public:
    class FileHeader {
    public:
        u32 GetInfoBlockSize() const;
        u32 GetStringBlockSize() const;

    private:
        u8 _00[0x10];
    };
};

}  // namespace detail
}  // namespace atk
}  // namespace nn
