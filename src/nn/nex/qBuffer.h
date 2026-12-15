#pragma once

#include <nn/nex/RefCountedObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Byte buffer whose content is kept in a reference counted allocation.
class qBuffer : public RefCountedObject {
public:
    ~qBuffer() override;

    /// Appends a copy of the data, growing the allocation when the content does not fit.
    void push_back(const u8* data, size_t size);

private:
    u8* mBuffer;     // 0x10
    u8* mRead;       // 0x18
    u8* mWrite;      // 0x20
    u8* mEnd;        // 0x28
    size_t mOffset;  // 0x30
};

}  // namespace nn::nex
