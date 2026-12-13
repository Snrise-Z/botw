#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace aal {
class Shape;
}

namespace ksys {

namespace phys {
class RigidBody;
}  // namespace phys

namespace world {

/// A tornado managed by the chemical manager.
class Tornado {
public:
    Tornado();
    virtual ~Tornado();

private:
    void* _8 = nullptr;                     // 0x08
    phys::RigidBody* mRigidBody = nullptr;  // 0x10
    u8 _18[0x0c];                           // 0x18
    f32 _24 = 1.0f;                         // 0x24
    f32 _28 = 1.0f;                         // 0x28
    void* _30 = nullptr;                    // 0x30
    f32 _38 = 0.0f;                         // 0x38
    void* _40 = nullptr;                    // 0x40
    f32 _48 = 0.0f;                         // 0x48
    aal::Shape* mShape = nullptr;           // 0x50
};
KSYS_CHECK_SIZE_NX150(Tornado, 0x58);

}  // namespace world
}  // namespace ksys
