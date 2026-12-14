#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "aal/FixedNamedObj.h"

namespace sead {
class DrawContext;
class TextWriter;
}  // namespace sead

namespace aal {

class Curve3DDrawArg;

/// Base class for the attenuation curves.
class Curve : public FixedNamedObj<32> {
    SEAD_RTTI_BASE(Curve)
public:
    ~Curve() override;

    struct DrawGraphArg;

    virtual f32 interpolate(f32 param) const;
    virtual f32 getCullingStartDistance() const;

private:
    u8 _50[0x18];  // 0x50
};
static_assert(sizeof(Curve) == 0x68, "aal::Curve size mismatch");

}  // namespace aal
