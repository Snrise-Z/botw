#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "aal/FixedNamedObj.h"

namespace sead {
class Camera;
class DrawContext;
class Projection;
class TextWriter;
class Viewport;
}  // namespace sead

namespace aal {

class Curve3DDrawArg;

/// Base class for the attenuation curves.
class Curve : public FixedNamedObj<32> {
    SEAD_RTTI_BASE(Curve)
public:
    ~Curve() override {}

    struct DrawGraphArg;

    virtual f32 interpolate(f32 param) const;
    virtual f32 getCullingStartDistance() const;
    virtual void drawGraph(sead::DrawContext* context, sead::TextWriter* writer,
                           const DrawGraphArg* arg) const;
    virtual void draw3DGraph(sead::DrawContext* context, const sead::Camera& camera,
                             const sead::Projection& projection, const sead::Viewport& viewport,
                             const Curve3DDrawArg* arg) const;
    virtual void saveToXmlDocument(bool flag);
    virtual void loadFromXmlDocument(const sead::SafeString& path);

private:
    u8 _50[0x18];  // 0x50
};
static_assert(sizeof(Curve) == 0x68, "aal::Curve size mismatch");

}  // namespace aal
