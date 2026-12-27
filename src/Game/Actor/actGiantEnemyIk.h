#pragma once

#include "Game/Actor/actGiantEnemyIkBase.h"

namespace sead {
class Heap;
}

namespace uking::act {

class GiantArmIk;
class GiantEnemyLegsIk;

/// The Hinox has a dedicated arm controller and one pair of legs.
class GiantEnemyIk : public GiantEnemyIkBase {
    SEAD_RTTI_OVERRIDE(GiantEnemyIk, GiantEnemyIkBase)

public:
    ~GiantEnemyIk() override;
    void clearLegIkDeepRaycast() override;
    ksys::phys::IkControllerBase* getArmIk() override;
    void* getIkController() override;
    void setLegIkEnabled(bool enabled) override;
    void setLegIkEnabledByBone(const sead::SafeString& name, bool enabled) override;
    void setLegIkDeepRaycastByBone(const sead::SafeString& name, bool enabled) override;

private:
    /* 0x10 */ GiantArmIk* mArmIk = nullptr;
    /* 0x18 */ GiantEnemyLegsIk* mLegsIk = nullptr;
};
KSYS_CHECK_SIZE_NX150(GiantEnemyIk, 0x20);

/// Creates the IK controller used by a giant (Hinox).
GiantEnemyIkBase* createGiantEnemyIk(sead::Heap* heap, GiantEnemy* giant);

/// Creates the IK controller used by a Stone Talus.
GiantEnemyIkBase* createGolemIk(sead::Heap* heap, GiantEnemy* giant);

}  // namespace uking::act
