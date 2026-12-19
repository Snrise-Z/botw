#pragma once

#include <basis/seadTypes.h>

namespace ksys::gfx {

/// Captures the environment into a cube map. Its full layout has not been decompiled yet; only the
/// functions used by the world managers are declared here.
class EnvCubeMapCapture {
public:
    /// Selects the capture preset @a type (0 or 1).
    void setType(int type);
};

}  // namespace ksys::gfx
