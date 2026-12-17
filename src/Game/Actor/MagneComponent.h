#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadAtomic.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking {

/// The "magnesis" component of an actor. Tracks whether the actor is currently grabbed by the
/// Magnesis rune and lets the actor react to that state.
class MagneComponent {
    SEAD_RTTI_BASE(MagneComponent)
public:
    virtual bool isMagneGrabbed() const;

    // The remaining virtual functions are declared so that the vtable layout matches the original.
    // Their signatures are only known for the ones that other decompiled code calls.
    virtual void setMagneEnabled(bool enabled);
    virtual bool isMagneEnabled() const;
    virtual void init(ksys::act::Actor* actor);
    virtual void updateMagneGrabState();
    virtual void calcMagneGrab();
    virtual void updateMagneConnectEffectMtx();
    virtual bool isMagneGrabBlockedByContact() const;
    /// Writes the position the component is currently grabbing to @a pos. When @a out_valid is
    /// not null it is set to whether the position could be determined.
    virtual void getMagneGrabPos(sead::Vector3f* pos, bool* out_valid);
    virtual void startMagneGrab();
    virtual void requestCancelMagneGrab();
    virtual void cancelMagneGrabIfTarget_1();
    virtual void cancelMagneGrabIfTarget_0();
    /// Whether the component is currently grabbing (bit 1 of the component flags).
    virtual bool isMagneGrabActiveMaybe() const;

    /* 0x08 */ void* _8 = nullptr;
    /* 0x10 */ sead::Atomic<u32> mFlags{};
};
KSYS_CHECK_SIZE_NX150(MagneComponent, 0x18);

}  // namespace uking
