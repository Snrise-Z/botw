/**
 * @file MemorySoundArchive.h
 * @brief Sound archive backed by an image in memory.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/SoundArchive.h>

namespace nn {
namespace atk {

/// Sound archive that reads its data out of an image that is already loaded in memory.
class MemorySoundArchive : public SoundArchive {
public:
    MemorySoundArchive();
    ~MemorySoundArchive() override;

    /// Sets up the archive from the given sound archive image.
    bool Initialize(const void* data);
    void Finalize();

    const void* detail_GetFileAddress(u32 id) const override;
    u64 detail_GetRequiredStreamBufferSize() const override { return 0x20; }
    void* OpenStream(void* buffer, u64 bufferSize, s64 offset, u64 size) const override;
    void* OpenExtStream([[maybe_unused]] void* buffer, [[maybe_unused]] u64 bufferSize,
                        [[maybe_unused]] const char* path, [[maybe_unused]] void* extBuffer,
                        [[maybe_unused]] u64 extSize) const override {
        return nullptr;
    }

private:
    const void* mData;  // 0x2a0
    u8 _2a8[0x50];      // 0x2a8 sound archive file reader
};

static_assert(sizeof(MemorySoundArchive) == 0x2f8, "nn::atk::MemorySoundArchive size mismatch");

}  // namespace atk
}  // namespace nn
