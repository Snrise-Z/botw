#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

/// Interface for objects that can hold chemical bodies. `Body` implements it.
class ObjectHolder {
    SEAD_RTTI_BASE(ObjectHolder)
public:
    virtual ~ObjectHolder();

    virtual void m4() {}
    virtual const sead::Vector3f& getPosition() const { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& getRotation() const { return sead::Vector3f::zero; }
    virtual void m7() {}
    virtual void m8() {}
    virtual void m9() {}
    virtual void m10() {}
    virtual void m11() {}
    virtual void m12() {}
    virtual const sead::SafeString& getName() const { return sead::SafeString::cEmptyString; }
    virtual void m14() {}
    virtual s32 m15() const { return 0; }
    virtual s32 m16() const { return 0; }
    virtual s32 m17() const { return 0; }
    virtual s32 m18() const { return 0; }
    virtual s32 m19() const { return 0; }
    virtual s32 m20() const { return 0; }
    virtual s32 m21() const { return 0; }
    virtual bool m22() const { return true; }
    virtual f32 m23() const { return 1.0f; }
    virtual f32 m24() const { return 1.0f; }
    virtual f32 m25() const { return 1.0f; }
    virtual f32 m26() const { return 1.0f; }
    virtual void m27() {}
    virtual s32 m28() const { return 0; }
    virtual bool m29() const { return true; }
    virtual f32 m30() const { return 1.0f; }
    virtual bool m31() const { return true; }
    virtual void m32() {}
    virtual s32 m33() const { return 0; }
    virtual void m34() {}
    virtual s32 m35() const { return 0; }
    virtual bool m36() const { return true; }
};

}  // namespace ksys::chm
