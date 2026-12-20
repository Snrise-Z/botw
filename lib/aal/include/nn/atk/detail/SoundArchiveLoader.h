/**
 * @file SoundArchiveLoader.h
 * @brief Loads sound data out of a sound archive.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {

class SoundArchive;
class SoundMemoryAllocatable;

namespace detail {

class SoundArchiveLoader {
public:
    SoundArchiveLoader();
    virtual ~SoundArchiveLoader();

    void SetSoundArchive(const SoundArchive* archive);
    bool IsAvailable() const;
    bool LoadData(u32 id, SoundMemoryAllocatable* heap, u32 flags, u64 offset);
    bool LoadData(const char* name, SoundMemoryAllocatable* heap, u32 flags, u64 offset);
    bool LoadSequenceSound(u32 id, SoundMemoryAllocatable* heap, u32 flags, u64 offset);

private:
    const SoundArchive* mSoundArchive;  // 0x08
    u8 _10[0x08];                       // 0x10
};

}  // namespace detail
}  // namespace atk
}  // namespace nn
