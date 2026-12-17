#pragma once

#include <nn/nex/RefCountedObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Byte buffer whose content is kept in a reference counted allocation.
class qBuffer : public RefCountedObject {
public:
    /// Creates an empty buffer with room for `size` bytes. The allocation is at least 10 bytes
    /// long, so that pushing a few bytes does not have to grow it right away.
    qBuffer(size_t size = 0, size_t offset = 0);
    ~qBuffer() override;

    /// Appends a copy of the data, growing the allocation when the content does not fit.
    void push_back(const u8* data, size_t size);

    /// Removes the content: the read and write positions go back in front of the data.
    void clear();

private:
    u8* mBuffer;     // 0x10
    u8* mRead;       // 0x18
    u8* mWrite;      // 0x20
    u8* mEnd;        // 0x28
    size_t mOffset;  // 0x30
};

}  // namespace nn::nex
