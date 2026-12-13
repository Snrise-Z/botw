#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/Utils/Types.h"

namespace aal {
class Shape;
}

namespace ksys::phys {
class RigidBody;
}

namespace xlink2 {
class Event;
class EventSLink;
}  // namespace xlink2

namespace ksys::world {

/// A capsule-shaped volume used by the wind control actions to apply wind to actors.
class WindCapsule {
public:
    WindCapsule();
    virtual ~WindCapsule();

    /// Removes the capsule from the physics world and fades its effect and sound links.
    void deinit(bool resetLinks);

private:
    void* _8;                           // 0x08
    ksys::phys::RigidBody* mRigidBody;  // 0x10
    u8 mFlags;                          // 0x18
    f32 _1c;                            // 0x1c
    sead::Matrix34f mMatrix;            // 0x20
    f32 _50;                            // 0x50
    f32 _54;                            // 0x54
    xlink2::Event* mEventELink;         // 0x58
    s32 mEventELinkCreateId;            // 0x60
    xlink2::EventSLink* mEventSLink;    // 0x68
    s32 mEventSLinkCreateId;            // 0x70
    aal::Shape* mShape;                 // 0x78
    u8 _80;                             // 0x80
};
KSYS_CHECK_SIZE_NX150(WindCapsule, 0x88);

}  // namespace ksys::world
