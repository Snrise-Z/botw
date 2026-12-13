#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <xlink2/xlink2HandleELink.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {

namespace act {
class Actor;
}

namespace phys {
class ContactPointInfo;
class RigidBody;
}  // namespace phys

namespace world {

/// A body of water that can be emitted by actors such as WaterEmitter.
class ElementWater : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementWater, chm::Element)
public:
    struct Params {
        f32 mParam20 = 1.0f;   // 0x00
        f32 mParam24 = 10.0f;  // 0x04
        f32 mParam28 = 30.0f;  // 0x08
        u8 mFlags = 1;         // 0x0c
    };

    struct InitArg {
        act::Actor* mActor;         // 0x00
        sead::Vector3f mPosition;   // 0x08
        sead::Vector3f mDirection;  // 0x14
        Params mParams;             // 0x20
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x30);

    static ElementWater* create(const InitArg& arg);
    ElementWater(const InitArg& arg, sead::Heap* heap);
    ~ElementWater() override;

private:
    void* _48 = nullptr;                                  // 0x48
    phys::RigidBody* mSensorBody = nullptr;               // 0x50
    phys::RigidBody* mRigidBody = nullptr;                // 0x58
    phys::ContactPointInfo* mContactPointInfo = nullptr;  // 0x60
    xlink2::HandleELink mELink;                           // 0x68
    xlink2::HandleELink mSubELink;                        // 0x78
    void* _88 = nullptr;                                  // 0x88
    sead::Vector3f mPosition = sead::Vector3f::zero;      // 0x90
    sead::Vector3f mDirection = sead::Vector3f::ex;       // 0x9c
    Params mParams;                                       // 0xa8
    act::BaseProcHandle mProcHandle;                      // 0xb8
    act::InstParamPack mInstParams;                       // 0xc8
    u8 _1a0 = 0;                                          // 0x1a0
    f32 _1a4 = 0.0f;                                      // 0x1a4
    f32 _1a8 = 10.0f;                                     // 0x1a8
    f32 _1ac = 0.75f;                                     // 0x1ac
};
KSYS_CHECK_SIZE_NX150(ElementWater, 0x1b0);

/// Creates and registers an ElementWater. This is the unnamed function at 0x71010ea040.
ElementWater* createElementWater(chm::World* world, const ElementWater::InitArg& arg);

}  // namespace world
}  // namespace ksys
