#pragma once

#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::world {

/// Tag that links a far chemical object's rigid body back to its owner.
class ChemicalUserTag : public phys::UserTag {
    SEAD_RTTI_OVERRIDE(ChemicalUserTag, phys::UserTag)
public:
    ChemicalUserTag() = default;
    ~ChemicalUserTag() override = default;
};
KSYS_CHECK_SIZE_NX150(ChemicalUserTag, 0x8);

}  // namespace ksys::world
