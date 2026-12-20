#pragma once

#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn::nex {

/// NUL-terminated string that keeps short contents in an inline buffer.
class String : public RootObject {
public:
    ~String() override;

    /// Replaces the content with the text formatted from the printf-style arguments.
    void Format(const char* format, ...);
    /// Releases the heap buffer once the content no longer fits in the inline buffer.
    void DeleteContent();

private:
    char mInlineBuffer[0x10];  // 0x08
    char* mBuffer;             // 0x18
    size_t mBufferSize;        // 0x20
};

}  // namespace nn::nex
