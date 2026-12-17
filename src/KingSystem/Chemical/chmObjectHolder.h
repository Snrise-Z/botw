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
/// its holder and queries it through this interface. The base class provides neutral defaults
/// (no-ops, 0, false or 1.0f) for every slot.
///
/// Only the transform and name getters have an identified purpose. `Body`'s overrides and the
/// chemical simulation that queries the other slots have not been decompiled yet, so the
/// remaining names only reflect the shape of the slot (a hook or a value query with its default)
/// and carry the `Maybe` suffix used elsewhere in this subsystem.
class ObjectHolder {
    SEAD_RTTI_BASE(ObjectHolder)
public:
    virtual ~ObjectHolder();

    /// Empty hook; the destructor calls it.
    virtual void onDestroy() {}
    virtual const sead::Vector3f& getPosition() const { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& getRotation() const { return sead::Vector3f::zero; }
    /// Empty hook. `chm::Object` calls it before one of its other queries.
    virtual void update() {}
    /// Empty hook called with the chemical object as its argument.
    virtual void notifyMaybe(Object& object) {}
    virtual void syncMaybe() {}
    virtual void onStateChangedMaybe() {}
    virtual void onElementChangedMaybe() {}
    virtual void resetMaybe() {}
    virtual const sead::SafeString& getName() const { return sead::SafeString::cEmptyString; }
    virtual void onWorldChangedMaybe() {}
    /// Value query with a default of 0. `chm::Object` tests the result of this one as a
    /// condition.
    virtual s32 isIgnitedMaybe() const { return 0; }
    virtual s32 isSuppressedMaybe() const { return 0; }
    /// Value query with a default of 0; `chm::Object` tests the result as a condition.
    virtual s32 isAffectedMaybe() const { return 0; }
    virtual s32 canReactMaybe() const { return 0; }
    virtual s32 isFrozenMaybe() const { return 0; }
    virtual s32 isWetMaybe() const { return 0; }
    virtual s32 isShockedMaybe() const { return 0; }
    /// Value query with a default of true.
    virtual bool isEnabledMaybe() const { return true; }
    /// Value query with a default of 1.0f.
    virtual f32 getWarmthRateMaybe() const { return 1.0f; }
    virtual f32 getWetnessRateMaybe() const { return 1.0f; }
    virtual f32 getMassMaybe() const { return 1.0f; }
    virtual f32 getBurningRateMaybe() const { return 1.0f; }
    virtual void onResetMaybe() {}
    virtual s32 getCountMaybe() const { return 0; }
    virtual bool isAliveMaybe() const { return true; }
    virtual f32 getRateScaleMaybe() const { return 1.0f; }
    /// Value query with a default of true; `chm::Object` tests the result as a condition.
    virtual bool isEligibleMaybe() const { return true; }
    virtual void onFrameMaybe() {}
    virtual s32 getModeMaybe() const { return 0; }
    /// Empty hook; `chm::Object` calls it while it is torn down.
    virtual void onReleaseMaybe() {}
    /// Value query with a default of 0; `chm::Object` tests the result as a condition.
    virtual s32 isDetachedMaybe() const { return 0; }
    virtual bool isActiveMaybe() const { return true; }
};

}  // namespace ksys::chm
