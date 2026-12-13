#include "KingSystem/World/worldChemicalFarObj.h"

#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/World/worldActorWorldInfo.h"

namespace ksys::world {

ChemicalFarObj::~ChemicalFarObj() {
    if (mWorldInfo) {
        delete mWorldInfo;
        mWorldInfo = nullptr;
    }

    if (mRigidBody) {
        delete mRigidBody;
        mRigidBody = nullptr;
    }
}

}  // namespace ksys::world
