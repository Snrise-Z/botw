#pragma once

#include <basis/seadTypes.h>

namespace agl::lyr {

class DrawMethod;

/// A rendering layer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface the decompiled callers need.
class Layer {
public:
    DrawMethod* pushBackDrawMethod(u32 render_step, DrawMethod* method);
    DrawMethod* pushBackDrawMethod(DrawMethod* method);
};

}  // namespace agl::lyr
