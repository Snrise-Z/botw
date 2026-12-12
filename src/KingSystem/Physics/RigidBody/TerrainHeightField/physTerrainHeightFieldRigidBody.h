#pragma once

#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace ksys::phys {

class TerrainHeightFieldRigidBody : public RigidBody {
    SEAD_RTTI_OVERRIDE(TerrainHeightFieldRigidBody, RigidBody)
public:
    ~TerrainHeightFieldRigidBody() override;

    bool getD8() const { return _d8; }

private:
    void* _d0{};
    bool _d8 = false;
};
KSYS_CHECK_SIZE_NX150(TerrainHeightFieldRigidBody, 0xE0);

}  // namespace ksys::phys
