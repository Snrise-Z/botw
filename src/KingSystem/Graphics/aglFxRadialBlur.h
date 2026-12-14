#pragma once

#include <basis/seadTypes.h>

namespace agl::fx {

/// The radial blur post effect.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface the decompiled callers need.
class RadialBlur {
public:
    /// The parameters of one blur.
    class BlurParameter {
    public:
        BlurParameter();

    private:
        u8 _0[0x74];
    };

    void calc();
};

}  // namespace agl::fx
