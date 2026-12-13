#pragma once

#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace ksys::phys {

class TerrainHeightFieldRigidBody : public RigidBody {
    SEAD_RTTI_OVERRIDE(TerrainHeightFieldRigidBody, RigidBody)
public:
    ~TerrainHeightFieldRigidBody() override;

    /// Whether impulse scaling should be applied to contacts with character controllers.
    bool getImpulseScalingEnabled() const { return mImpulseScalingEnabled; }

private:
    void* mHeightField{};                 // 0xd0
    bool mImpulseScalingEnabled = false;  // 0xd8
};
KSYS_CHECK_SIZE_NX150(TerrainHeightFieldRigidBody, 0xE0);

}  // namespace ksys::phys
