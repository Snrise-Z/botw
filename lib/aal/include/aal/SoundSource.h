#pragma once

#include <basis/seadTypes.h>

namespace aal {

class SpatialCalculator;

/// A sound source. Only the members and methods used by decompiled code are modelled.
class SoundSource {
public:
    SpatialCalculator* getSpatialCalculator() const { return mSpatialCalculator; }

private:
    u8 _0[0x1a0];                           // 0x000
    SpatialCalculator* mSpatialCalculator;  // 0x1a0
};

}  // namespace aal
