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
/// (no-ops, 0, false or 1.0f); `Body` overrides most of the slots.
///
/// Neither `Body` nor the chemical simulation that uses it has been decompiled yet, so apart
/// from the transform/name getters none of these slots has an identified purpose. The names
/// only describe the shape of the slot (a hook, an integer or a floating point query and its
/// default) and therefore carry the `Maybe` suffix used elsewhere in this subsystem.
class ObjectHolder {
    SEAD_RTTI_BASE(ObjectHolder)
public:
    virtual ~ObjectHolder();

    /// Empty hook; the destructor calls it.
    virtual void onDestroy() {}
    virtual const sead::Vector3f& getPosition() const { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& getRotation() const { return sead::Vector3f::zero; }
    /// Empty hook. Purpose unknown; `chm::Object` calls it before one of its other queries.
    virtual void update() {}
    /// Empty hook called with the chemical object as its argument. Purpose unknown.
    virtual void notifyMaybe(Object& object) {}
    /// Empty hook. Purpose unknown.
    virtual void syncMaybe() {}
    virtual void onPreUpdateMaybe() {}
    virtual void onPostUpdateMaybe() {}
    virtual void resetMaybe() {}
    virtual const sead::SafeString& getName() const { return sead::SafeString::cEmptyString; }
    virtual void onWorldChangeMaybe() {}
    /// Integer query whose default is 0. Purpose unknown.
    virtual s32 getFlagMaybe() const { return 0; }
    virtual s32 getQueryMaybe() const { return 0; }
    virtual s32 getTypeMaybe() const { return 0; }
    virtual s32 getKindMaybe() const { return 0; }
    virtual s32 getModeMaybe() const { return 0; }
    virtual s32 getOptionMaybe() const { return 0; }
    virtual s32 getPropertyMaybe() const { return 0; }
    /// Query whose default is true. Purpose unknown.
    virtual bool isEnabledMaybe() const { return true; }
    /// Floating point query whose default is 1.0f. Purpose unknown.
    virtual f32 getRateMaybe() const { return 1.0f; }
    virtual f32 getScaleMaybe() const { return 1.0f; }
    virtual f32 getFactorMaybe() const { return 1.0f; }
    virtual f32 getWeightMaybe() const { return 1.0f; }
    /// Empty hook. Purpose unknown.
    virtual void onEventMaybe() {}
    /// Integer query whose default is 0. Purpose unknown.
    virtual s32 getCountMaybe() const { return 0; }
    /// Query whose default is true. Purpose unknown.
    virtual bool isAliveMaybe() const { return true; }
    /// Floating point query whose default is 1.0f. Purpose unknown.
    virtual f32 getRatioMaybe() const { return 1.0f; }
    /// Query whose default is true. Purpose unknown.
    virtual bool isValidMaybe() const { return true; }
    /// Empty hook. Purpose unknown.
    virtual void onFrameMaybe() {}
    /// Integer query whose default is 0. Purpose unknown.
    virtual s32 getStageMaybe() const { return 0; }
    /// Empty hook; `chm::Object` calls it while it is torn down.
    virtual void onReleaseMaybe() {}
    /// Integer query whose default is 0. Purpose unknown.
    virtual s32 getLevelMaybe() const { return 0; }
    /// Query whose default is true. Purpose unknown.
    virtual bool isReadyMaybe() const { return true; }
};

}  // namespace ksys::chm
