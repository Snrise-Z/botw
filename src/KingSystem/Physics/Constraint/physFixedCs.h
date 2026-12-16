#pragma once

#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::phys {

/// A fixed constraint that keeps a bone attached to a physics body at a fixed transform.
class FixedCs : public Constraint {
    SEAD_RTTI_OVERRIDE(FixedCs, Constraint)
public:
    /// Parameters used to create a fixed constraint.
    struct Param {
        u8 _00[0x18] = {};
        bool _18 = true;                                 // 0x18
        bool _19 = true;                                 // 0x19
        u8 _1a[0x1c - 0x1a] = {};                        // 0x1a
        f32 _1c = 1000000.0f;                            // 0x1c
        bool _20 = true;                                 // 0x20
        u8 _21[0x24 - 0x21] = {};                        // 0x21
        sead::Matrix34f mMtxA = sead::Matrix34f::ident;  // 0x24
        sead::Matrix34f mMtxB = sead::Matrix34f::ident;  // 0x54
    };

    static FixedCs* make(const Param& param, ksys::act::Actor* actor);
};

}  // namespace ksys::phys
