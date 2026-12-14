#pragma once

#include <basis/seadTypes.h>

namespace aal {
namespace comm {

/// A command sent to the developer asset server.
enum class Command : s32 {
    StopPreview = 0x68,
};

}  // namespace comm
}  // namespace aal
