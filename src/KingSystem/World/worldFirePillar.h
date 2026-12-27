#pragma once

#include <math/seadMatrix.h>
#include <xlink2/xlink2HandleELink.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {

namespace act {
class Actor;
}  // namespace act

namespace phys {
class RigidBody;
}  // namespace phys

namespace world {

class ElementChemiFire;

/// A pillar of fire used by sensor-expanding actions.
class FirePillar {
public:
    FirePillar();
    virtual ~FirePillar();

    void init(const sead::Matrix34f& mtx, f32 height, f32 radius, sead::Heap* heap,
              act::Actor* actor);
    void setMtx(const sead::Matrix34f& mtx);
    void setRadius(f32 radius);
    void setHeight(f32 height);
    void start(u32 flags);
    void stop(bool reset_links);

    phys::RigidBody* getRigidBody() const { return mRigidBody; }

private:
    ElementChemiFire* mElement = nullptr;           // 0x08
    phys::RigidBody* mRigidBody = nullptr;          // 0x10
    u32 mElementType = 0;                           // 0x18
    act::Actor* mActor = nullptr;                   // 0x20
    sead::Matrix34f mMtx = sead::Matrix34f::ident;  // 0x28
    f32 mHeight = 1.0f;                             // 0x58
    f32 mRadius = 1.0f;                             // 0x5c
    xlink2::HandleELink mELink;                     // 0x60
};
KSYS_CHECK_SIZE_NX150(FirePillar, 0x70);

}  // namespace world
}  // namespace ksys
