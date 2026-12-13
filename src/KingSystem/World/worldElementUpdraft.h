#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace aal {
class Shape;
}

namespace ksys {

namespace phys {
class RigidBody;
}  // namespace phys

namespace world {

/// An updraft column that lifts actors upwards.
class ElementUpdraft : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementUpdraft, chm::Element)
public:
    struct InitArg {
        phys::RigidBody* mRigidBody;  // 0x00
        f32 _8;                       // 0x08
        f32 _c;                       // 0x0c
        f32 _10;                      // 0x10
        f32 _14;                      // 0x14
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x18);

    ElementUpdraft(const InitArg& arg, sead::Heap* heap);
    ~ElementUpdraft() override;

private:
    u8 _48[8];                              // 0x48
    phys::RigidBody* mRigidBody = nullptr;  // 0x50
    f32 _58 = 0.0f;                         // 0x58
    f32 _5c = 0.0f;                         // 0x5c
    f32 _60 = 0.0f;                         // 0x60
    f32 _64 = 0.0f;                         // 0x64
    bool _68 = false;                       // 0x68
    bool _69 = false;                       // 0x69
    u8 _6a[6];                              // 0x6a
    xlink2::HandleELink mELink;             // 0x70
    xlink2::HandleSLink mSLink;             // 0x80
    aal::Shape* mShape = nullptr;           // 0x90
    f32 _98 = 0.0f;                         // 0x98
};
KSYS_CHECK_SIZE_NX150(ElementUpdraft, 0xa0);

}  // namespace world
}  // namespace ksys
