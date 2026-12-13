#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {

namespace phys {
class RigidBody;
}

namespace chm {
class World;
}

namespace world {

/// A burning fire element emitted by fire-based actors.
class ElementChemiFire : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementChemiFire, chm::Element)
public:
    struct InitArg {
        u32 mElementType;             // 0x00
        u32 mFlags;                   // 0x04
        phys::RigidBody* mRigidBody;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x10);

    ElementChemiFire(const InitArg& arg, sead::Heap* heap);
    ~ElementChemiFire() override;

    static ElementChemiFire* create(chm::World* world, const InitArg& arg);

private:
    u64 _48;                      // 0x48
    u32 mElementType;             // 0x50
    u32 mFlags;                   // 0x54
    phys::RigidBody* mRigidBody;  // 0x58
};
KSYS_CHECK_SIZE_NX150(ElementChemiFire, 0x60);

/// A fire element that is stuck to a burning plant.
class ElementChemiFirePlant : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementChemiFirePlant, chm::Element)
public:
    struct InitArg {
        void* mUser;  // 0x00
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x08);

    ElementChemiFirePlant(const InitArg& arg, sead::Heap* heap);
    ~ElementChemiFirePlant() override;

private:
    u64 _48;      // 0x48
    void* mUser;  // 0x50
};
KSYS_CHECK_SIZE_NX150(ElementChemiFirePlant, 0x58);

}  // namespace world
}  // namespace ksys
