#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
class Camera;
class DrawContext;
class Projection;
class TextWriter;
class Viewport;
}  // namespace sead

namespace aal {

class Curve3DDrawArg;

/// Base class of the audio attenuation curves. Only the interface needed so far is modelled.
class Curve {
public:
    /// Extra parameters for the 2D graph drawing routines.
    struct DrawGraphArg;

    Curve() = default;
    virtual ~Curve() = default;

    virtual void drawGraph(sead::DrawContext* context, sead::TextWriter* writer,
                           const DrawGraphArg* arg) const {}
    virtual void draw3DGraph(sead::DrawContext* context, const sead::Camera& camera,
                             const sead::Projection& projection, const sead::Viewport& viewport,
                             const Curve3DDrawArg* arg) const {}
    virtual void saveToXmlDocument(bool flag) {}
    virtual void loadFromXmlDocument(const sead::SafeStringBase<char>& file_name) {}
    virtual f32 getCullingStartDistance() const { return 0.0f; }
};

}  // namespace aal
