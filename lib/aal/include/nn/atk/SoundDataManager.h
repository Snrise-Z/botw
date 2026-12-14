/**
 * @file SoundDataManager.h
 * @brief Sound data management implementation.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/detail/SoundArchiveLoader.h>

namespace nn {
namespace atk {

class SoundArchive;

class SoundDataManager {
public:
    SoundDataManager();
    virtual ~SoundDataManager();

    virtual void InvalidateData(void const*, void const*);
    virtual void SetFileAddressToTable(u32, void const*);
    virtual u64 GetFileAddressFromTable(u32) const;
    virtual u32 GetFileAddressImpl(u32) const;

    u64 GetRequiredMemSize(const SoundArchive* archive) const;
    void Initialize(const SoundArchive* archive, void* buffer, u64 size);
    void Finalize();

    /// Loader base subobject used to read the archive's data.
    detail::SoundArchiveLoader& getSoundArchiveLoader() { return mSoundArchiveLoader; }

private:
    u8 _08[0x10];                                    // 0x08
    detail::SoundArchiveLoader mSoundArchiveLoader;  // 0x18
    u8 _rest[0x240 - 0x18 - sizeof(detail::SoundArchiveLoader)];
};

static_assert(sizeof(SoundDataManager) == 0x240, "nn::atk::SoundDataManager size mismatch");

}  // namespace atk
}  // namespace nn
