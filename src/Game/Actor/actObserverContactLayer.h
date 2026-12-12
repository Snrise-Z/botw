#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Physics/physDefines.h"

namespace uking::act {

/// A contact layer that an actor observer wants to be notified about.
struct ObserverContactLayer {
    ksys::phys::ContactLayer layer = ksys::phys::ContactLayer::SensorEnd;
    /// Unknown; always false for the decompiled users of this type.
    bool isEnabled = false;

    // Non-trivial so that `new ObserverContactLayer[n]` is emitted with an array cookie, as in the
    // original.
    ~ObserverContactLayer() {}
};

}  // namespace uking::act
