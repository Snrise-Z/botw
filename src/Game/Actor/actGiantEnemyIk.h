#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::act {

class GiantArmIk;
class GiantEnemy;

/// Inverse kinematics controller of a giant. It owns the IK for the giant's arms and legs and
/// drives them from animation events.
class GiantEnemyIk {
    SEAD_RTTI_BASE(GiantEnemyIk)
public:
    /// Resets the IK state.
    virtual void reset();
    /// Advances the IK simulation.
    virtual void calc();
    virtual ~GiantEnemyIk();

    /// Clears the results of the deep raycasts used for the leg IK.
    virtual void clearLegIkDeepRaycast();

    /// Returns the IK controller for the giant's arms.
    virtual GiantArmIk* getArmIk();

    /// Returns the IK controller for the giant's legs.
    virtual void* getIkController();

    /// Enables or disables the IK for the leg with the given index.
    virtual void setLegIkEnabled(s32 index, bool enabled);

    /* 0x08 */ GiantEnemy* mGiant;
    /* 0x10 */ GiantArmIk* mArmIk;
    /* 0x18 */ void* mLegsIk;
};
KSYS_CHECK_SIZE_NX150(GiantEnemyIk, 0x20);

/// IK controller of a Stone Talus ("Golem").
class GolemIk : public GiantEnemyIk {
public:
    ~GolemIk() override;
};

/// Creates the IK controller used by a giant (Hinox).
GiantEnemyIk* createGiantEnemyIk(sead::Heap* heap, GiantEnemy* giant);

/// Creates the IK controller used by a Stone Talus.
GiantEnemyIk* createGolemIk(sead::Heap* heap, GiantEnemy* giant);

}  // namespace uking::act
