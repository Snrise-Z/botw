#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

struct DebugMessage {
    struct Buffer {
        ~Buffer() {
            if (buffer && mMarkAsShown)
                buffer[0x44] = 1;
        }

        char* buffer;
        /// Whether the message should be marked as shown when this buffer goes out of scope.
        bool mMarkAsShown;
    };

    DebugMessage() = default;
    explicit DebugMessage(const sead::SafeString& msg) : message(msg) {}

    virtual ~DebugMessage() { ; }

    Buffer log(const char* format, ...);

    static Buffer sBuffer;

    /// Non-zero once the instance already has a message waiting to be displayed.
    u64 mHasPendingMessage = 0;
    sead::FixedSafeString<64> message;
    sead::Color4f color = sead::Color4f::cWhite;
    /// Colour drawn behind the message text.
    sead::Color4f mBackgroundColor = sead::Color4f(0.3f, 0.3f, 0.3f, 0.8f);
    /// Whether log() may hand out a buffer for this instance.
    bool mIsEnabled = true;
    /// Whether the queued message is shown on screen.
    bool mIsVisible = true;
};
KSYS_CHECK_SIZE_NX150(DebugMessage, 0x90);

}  // namespace ksys
