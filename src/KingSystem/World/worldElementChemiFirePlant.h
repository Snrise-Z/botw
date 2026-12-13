#pragma once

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

namespace world {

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
