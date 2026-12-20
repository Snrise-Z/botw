/**
 * @file SoundArchiveLoader.h
 * @brief Loads sound data out of a sound archive.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/audio.h>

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

    /// Stores the address of the file with the given id and returns the address stored before.
    virtual const void* SetFileAddressToTable(u32 id, const void* address) = 0;
    /// Address stored for the file with the given id; null when none is stored.
    virtual const void* GetFileAddressFromTable(u32 id) const = 0;
    /// Address of the file with the given id. The sound archive is asked first; the file address
    /// table is the fallback for files the game loaded into memory itself.
    virtual const void* GetFileAddressImpl(u32 id) const = 0;
    /// Audio memory pool of the file with the given id; the loader fills the pool in when it
    /// attaches the loaded file to the audio renderer.
    virtual nn::audio::MemoryPoolType* GetMemoryPoolType(u32 id) const = 0;

private:
    const SoundArchive* mSoundArchive;  // 0x08
    u8 _10[0x08];                       // 0x10
};

}  // namespace detail
}  // namespace atk
}  // namespace nn
