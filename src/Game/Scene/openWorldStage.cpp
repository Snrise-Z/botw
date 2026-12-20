#include "Game/Scene/openWorldStage.h"

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshLoadMgr.h"
#include "KingSystem/Physics/System/physRigidBodyDividedMeshShapeMgr.h"
#include "KingSystem/Terrain/teraSystem.h"

namespace uking {

// NON_MATCHING: the base subobject constructors and the message transceiver setup are inlined into
// this constructor, so it is larger than the original; the same stores and calls are performed.
OpenWorldStage::OpenWorldStage()
    : OpenWorldStageTransceiver(this), mMapType(), mDebugStatus("OpenWorldStage初期化", 2) {
    mDrawMethodList.init(1, mDrawMethodList.getStorage());
}

// NON_MATCHING: the compiler emits the member and base destruction in a different order than the
// original's hand-written destructor.
OpenWorldStage::~OpenWorldStage() = default;

// NON_MATCHING: the navigation mesh loader and the player position are loaded in a different order
// than the original; the same calls and stores are performed.
void OpenWorldStage::preCalc() {
    if (ksys::tera::checkTeraSystemStatus())
        return;

    if (mPlayer) {
        const sead::Vector3f pos = mPlayer->getMtx().getTranslation();
        if (auto* load_mgr = ksys::phys::HavokAI::instance()->getNavMeshLoadMgr())
            load_mgr->loadAroundPosition(pos);
        if (mRigidBodyDividedMeshShapeMgr)
            mRigidBodyDividedMeshShapeMgr->setPosition(pos);
    }
}

// NON_MATCHING: the column and row clamps are emitted with a different expansion than the
// original; the resulting values are the same.
bool OpenWorldStage::getMapFileNameForPlayerPos(sead::BufferedSafeString& out) const {
    const sead::Vector3f pos = mPlayer->getMtx().getTranslation();
    s32 column = (static_cast<s32>(pos.x) + 5000) / 1000;
    s32 row = (static_cast<s32>(pos.z) + 4000) / 1000;
    if (column < 0)
        column = 0;
    else if (column > 9)
        column = 9;
    if (row < 0)
        row = 0;
    else if (row > 7)
        row = 7;
    return getMapFileName(out, column, row);
}

bool OpenWorldStage::getMapFileName(sead::BufferedSafeString& out, s32 column, s32 row) const {
    out.format("%c-%d/%c-%d", column + 'A', row + 1, column + 'A', row + 1);
    return true;
}

bool OpenWorldStage::fieldReceiveMessage(const ksys::Message& /*message*/) {
    return false;
}

}  // namespace uking
