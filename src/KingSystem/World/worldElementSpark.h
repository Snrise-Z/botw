#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {

namespace act {
class Actor;
}

namespace phys {
class RigidBody;
}  // namespace phys

namespace world {

/// A small spark emitted by flint and similar sources.
class ElementSpark : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementSpark, chm::Element)
public:
    struct Params {
        f32 mRadius = 1.0f;  // 0x00
        f32 mLife = 15.0f;   // 0x04
    };

    struct InitArg {
        act::Actor* mActor;        // 0x00
        sead::Vector3f mPosition;  // 0x08
        Params mParams;            // 0x14
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x20);

    static ElementSpark* create(const InitArg& arg);
    ElementSpark(const InitArg& arg, sead::Heap* heap);
    ~ElementSpark() override;

private:
    phys::RigidBody* mRigidBody = nullptr;            // 0x48
    ::eft::Effect mEffect;                            // 0x50
    act::Actor* mActor = nullptr;                     // 0x70
    sead::Vector3f mPosition = sead::Vector3f::zero;  // 0x78
    Params mParams;                                   // 0x84
};
KSYS_CHECK_SIZE_NX150(ElementSpark, 0x90);

}  // namespace world
}  // namespace ksys
