/**
 * @file ResExtUserData.h
 * @brief Extra user data attached to a pane.
 */

#pragma once

#include <cstdint>

namespace nn::ui2d {

/// Extra user data attached to a pane, as stored in the layout resource.
class ResExtUserData {
public:
    /// Returns the user data payload, which the callers treat as a string.
    const char* getData() const { return reinterpret_cast<const char*>(this) + dataOffset; }

    uint32_t nameOffset;  // 0x00
    uint32_t dataOffset;  // 0x04
    uint16_t dataLength;  // 0x08
    uint8_t dataType;     // 0x0a
    uint8_t _0b;          // 0x0b
};

}  // namespace nn::ui2d
