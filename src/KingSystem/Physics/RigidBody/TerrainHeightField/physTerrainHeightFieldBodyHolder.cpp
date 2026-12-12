#include "KingSystem/Physics/RigidBody/TerrainHeightField/physTerrainHeightFieldBodyHolder.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace ksys::phys {

TerrainHeightFieldBodyHolder::~TerrainHeightFieldBodyHolder() {
    if (mBody) {
        delete mBody;
        mBody = nullptr;
    }
}

}  // namespace ksys::phys
