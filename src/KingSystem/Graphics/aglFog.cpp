#include <environment/aglFog.h>

namespace agl::env {

Fog::~Fog() = default;

void Fog::drawDebug(DrawContext* context, const sead::Matrix34f&, const sead::Matrix44f&,
                    s32 index) const {
    drawFog(context, index, getStart(), getEnd(), getDirection(), getColor());
}

}  // namespace agl::env
