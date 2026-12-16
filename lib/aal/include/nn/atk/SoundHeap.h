/**
 * @file SoundHeap.h
 * @brief Sound heap implementation.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/SoundMemoryAllocatable.h>

namespace nn {
namespace atk {

/// Heap that sound data is loaded into.
class SoundHeap : public SoundMemoryAllocatable {
public:
    SoundHeap();
    virtual ~SoundHeap();

    bool Create(void* buffer, u64 size);
    void Destroy();

    virtual u64 Allocate(u64 size);
    virtual u64 Allocate(u64 size, void (*callback)(void*), void* arg);
    virtual u64 GetAllocateSize(u64 size, bool flag) const;

    /// Whether the heap has been created and is ready to receive sound data.
    bool isCreated() const { return mFrameHeap != nullptr; }

private:
    u8 _08[0x20];      // 0x08
    void* mFrameHeap;  // 0x28
    u8 _30[0x10];      // 0x30
};

static_assert(sizeof(SoundHeap) == 0x40, "nn::atk::SoundHeap size mismatch");

}  // namespace atk
}  // namespace nn
