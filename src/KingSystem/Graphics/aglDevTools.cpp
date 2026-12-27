#include <utility/aglDevTools.h>

namespace agl::utl::DevTools {

namespace {
f32 sMeterScale = 1.0f;
}  // namespace

void setMeterScale(f32 scale) {
    sMeterScale = scale;
}

f32 getMeterScale() {
    return sMeterScale;
}

f32 calcScale(f32 factor) {
    return sMeterScale * factor;
}

}  // namespace agl::utl::DevTools
