#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

class Object;

/// Interface for objects that can hold chemical bodies. `Body` implements it.
///
/// A `chm::Object` (the chemical state attached to an actor or a rigid body) keeps a pointer to
/// its holder and asks it for its transform, its flags and its rates, and notifies it when the
/// simulated state changes. The base class provides neutral defaults (no-ops, 0, false or 1.0f);
/// `Body` overrides most of them.
///
/// None of `Body`'s overrides nor the whole chemical simulation have been decompiled yet, so
/// where a slot's purpose could not be determined from the callers in the original binary the
/// name carries the `Maybe` suffix used elsewhere in this subsystem.
class ObjectHolder {
    SEAD_RTTI_BASE(ObjectHolder)
public:
    virtual ~ObjectHolder();

    /// Called by the destructor.
    virtual void onDestroy() {}
    virtual const sead::Vector3f& getPosition() const { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& getRotation() const { return sead::Vector3f::zero; }
    /// Refreshes the holder's state; the chemical object calls it right before it queries the
    /// holder's flags.
    virtual void update() {}
    /// Hands the chemical object to its holder when the object's state changed.
    virtual void notifyMaybe(Object& object) {}
    virtual void syncMaybe() {}
    virtual void onStateChangedMaybe() {}
    virtual void onElementChangedMaybe() {}
    virtual void resetMaybe() {}
    virtual const sead::SafeString& getName() const { return sead::SafeString::cEmptyString; }
    virtual void onWorldChangedMaybe() {}
    /// One of the holder's boolean queries. The chemical object tests each of them to decide
    /// whether an element reaction applies to the object it belongs to.
    virtual s32 isIgnitedMaybe() const { return 0; }
    virtual s32 isSuppressedMaybe() const { return 0; }
    virtual s32 isAffectedMaybe() const { return 0; }
    virtual s32 canReactMaybe() const { return 0; }
    virtual s32 isFrozenMaybe() const { return 0; }
    virtual s32 isWetMaybe() const { return 0; }
    virtual s32 isShockedMaybe() const { return 0; }
    virtual bool isVisibleMaybe() const { return true; }
    /// One of the neutral rates a holder reports; the chemical object uses them to scale the
    /// warmth, wetness and burning speeds it accumulates.
    virtual f32 getWarmthRateMaybe() const { return 1.0f; }
    virtual f32 getWetnessRateMaybe() const { return 1.0f; }
    virtual f32 getMassMaybe() const { return 1.0f; }
    virtual f32 getBurningRateMaybe() const { return 1.0f; }
    virtual void onResetMaybe() {}
    virtual s32 getCountMaybe() const { return 0; }
    virtual bool isAliveMaybe() const { return true; }
    virtual f32 getRateScaleMaybe() const { return 1.0f; }
    virtual bool isEligibleMaybe() const { return true; }
    virtual void onFrameMaybe() {}
    virtual s32 getModeMaybe() const { return 0; }
    virtual void onReleaseMaybe() {}
    virtual s32 isDetachedMaybe() const { return 0; }
    virtual bool isActiveMaybe() const { return true; }
};

}  // namespace ksys::chm
