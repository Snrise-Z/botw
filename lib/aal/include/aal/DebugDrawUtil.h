#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Camera;
class PrimitiveDrawer;
class Projection;
}  // namespace sead

namespace aal {

/// Helpers for setting up a sead::PrimitiveDrawer that draws in screen space.
class DebugDrawUtil {
public:
    static void initializePrimitiveDrawer(sead::PrimitiveDrawer* drawer, const sead::Camera& camera,
                                          const sead::Projection& projection);
};

}  // namespace aal
