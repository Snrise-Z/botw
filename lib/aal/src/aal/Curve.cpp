#include "aal/Curve.h"

namespace aal {

f32 Curve::getCullingStartDistance() const {
    return 0.0f;
}

void Curve::drawGraph(sead::DrawContext*, sead::TextWriter*, const DrawGraphArg*) const {}

void Curve::draw3DGraph(sead::DrawContext*, const sead::Camera&, const sead::Projection&,
                        const sead::Viewport&, const Curve3DDrawArg*) const {}

void Curve::saveToXmlDocument(bool) {}

void Curve::loadFromXmlDocument(const sead::SafeString&) {}

}  // namespace aal
