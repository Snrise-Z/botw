#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace aal {
class Shape;
}

namespace ksys {

namespace phys {
class RigidBody;
}  // namespace phys

namespace world {

class ElementDirectionalWind;

/// A tornado managed by the chemical manager.
class Tornado {
public:
    Tornado();
    virtual ~Tornado();

private:
    /// The directional wind element this tornado applies to actors.
    ElementDirectionalWind* mElement = nullptr;  // 0x08
    phys::RigidBody* mRigidBody = nullptr;       // 0x10
    /// The spawn position and cylinder dimensions below are filled in by Tornado's
    /// unnamed spawn helper (0x71010c5a10); the constructor leaves them untouched.
    sead::Vector3f mPos;           // 0x18
    f32 mHeight = 1.0f;            // 0x24
    f32 mRadius = 1.0f;            // 0x28
    void* _30 = nullptr;           // 0x30
    f32 _38 = 0.0f;                // 0x38
    void* _40 = nullptr;           // 0x40
    f32 _48 = 0.0f;                // 0x48
    aal::Shape* mShape = nullptr;  // 0x50
};
KSYS_CHECK_SIZE_NX150(Tornado, 0x58);

}  // namespace world
}  // namespace ksys
