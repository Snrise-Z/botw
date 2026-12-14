#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace aal {

/// Spatial calculator attached to a sound source. Only the members and methods used by
/// decompiled code are modelled.
class SpatialCalculator {
    SEAD_RTTI_BASE(SpatialCalculator)
public:
    /// Parameters needed to set up a spatial calculator.
    class Setting {
    public:
        void initialize();

    private:
        u8 _00[0x38];
    };
    static_assert(sizeof(Setting) == 0x38, "aal::SpatialCalculator::Setting size mismatch");

    virtual ~SpatialCalculator() = default;

    void detachShape(bool);
};

}  // namespace aal
