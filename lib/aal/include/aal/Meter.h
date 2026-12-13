#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Converts between in-game world units and metres.
class Meter {
public:
    /// Converts @a meter metres to an in-game world-unit length.
    static f32 toLength(f32 meter);
};

}  // namespace aal
