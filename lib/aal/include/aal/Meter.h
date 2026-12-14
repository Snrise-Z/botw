#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Converts between in-game world units and metres.
class Meter {
public:
    /// Converts @a meter metres to an in-game world-unit length.
    static f32 toLength(f32 meter);
    /// Converts @a length world-unit length to metres.
    static f32 toMeter(f32 length);
};

}  // namespace aal
