#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadAtomic.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// The "magnesis" component of an actor. Tracks whether the actor is currently grabbed by the
/// Magnesis rune and lets the actor react to that state.
class MagneComponent {
    SEAD_RTTI_BASE(MagneComponent)
public:
    virtual bool isMagneGrabbed() const;

    /* 0x08 */ void* _8 = nullptr;
    /* 0x10 */ sead::Atomic<u32> mFlags{};
};
KSYS_CHECK_SIZE_NX150(MagneComponent, 0x18);

}  // namespace uking
