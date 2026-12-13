#pragma once

#include <container/seadListImpl.h>

namespace aal {

/// Interface for objects that are processed once per audio frame.
class IAudioFrameProcess {
public:
    virtual ~IAudioFrameProcess() = default;

    virtual void audioFrameProcess_() = 0;

    sead::ListNode mListNode;  // 0x08
};
static_assert(sizeof(IAudioFrameProcess) == 0x18, "aal::IAudioFrameProcess size mismatch");

}  // namespace aal
