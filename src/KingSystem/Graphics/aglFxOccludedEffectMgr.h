#pragma once

#include <basis/seadTypes.h>

namespace agl::fx {

/// The manager that owns the occluded effects.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface the decompiled callers need.
class OccludedEffectMgr {
public:
    /// Returns the Ofx instance with the given index, or nullptr if there is none.
    template <typename T>
    T* getOfx(int index);
};

}  // namespace agl::fx
