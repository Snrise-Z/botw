#include "KingSystem/System/DebugMessage.h"

#include <cstdarg>

namespace ksys {

DebugMessage::Buffer DebugMessage::sBuffer;

// The format string and variadic arguments are unused by the original function: the message is
// produced elsewhere and log() only hands the pending buffer over to the caller.
DebugMessage::Buffer DebugMessage::log(const char* format, ...) {
    va_list args;
    va_start(args, format);

    Buffer buffer;
    if (mIsEnabled && mHasPendingMessage) {
        buffer.buffer = nullptr;
        buffer.mMarkAsShown = false;
    } else {
        buffer.buffer = sBuffer.buffer;
        buffer.mMarkAsShown = sBuffer.mMarkAsShown;
        sBuffer.mMarkAsShown = false;
    }

    va_end(args);
    return buffer;
}

}  // namespace ksys
