#pragma once

#include "Game/Actor/actGiantEnemyIkBase.h"

namespace uking::act {

class LegIkPair;
class LegIkPairWithExtraIk;

/// IK controller of a Stone Talus ("Golem"). Its arms also use the paired leg solver.
class GolemIk : public GiantEnemyIkBase {
    SEAD_RTTI_OVERRIDE(GolemIk, GiantEnemyIkBase)

public:
    ~GolemIk() override;
    void clearLegIkDeepRaycast() override;
    ksys::phys::IkControllerBase* getArmIk() override;
    void* getIkController() override;
    void setLegIkEnabled(bool enabled) override;
    void setLegIkEnabledByBone(const sead::SafeString& name, bool enabled) override;
    void setLegIkDeepRaycastByBone(const sead::SafeString& name, bool enabled) override;

private:
    /* 0x10 */ LegIkPair* mArmIk = nullptr;
    /* 0x18 */ LegIkPairWithExtraIk* mLegsIk = nullptr;
};
KSYS_CHECK_SIZE_NX150(GolemIk, 0x20);

}  // namespace uking::act
