#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace aal {

/// Converts between in-game world units and metres.
class Meter {
public:
    /// Converts @a meter metres to an in-game world-unit length.
    static f32 toLength(f32 meter);
    /// Converts an in-game world-unit length to metres.
    static f32 toMeter(f32 length);
    /// Converts @a vec metres to an in-game world-unit vector.
    static sead::Vector3f toLength(const sead::Vector3f& vec);
};

}  // namespace aal
