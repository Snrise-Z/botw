#pragma once

#include <basis/seadTypes.h>

namespace agl::sdw {

/// A depth shadow manager.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface and argument type the decompiled callers need.
class DepthShadow {
public:
    struct CallbackArg;
};

}  // namespace agl::sdw
