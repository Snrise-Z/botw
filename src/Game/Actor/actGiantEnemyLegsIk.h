#pragma once

#include <container/seadSafeArray.h>
#include "Game/Actor/actGiantEnemyFootIk.h"
#include "Game/Actor/actLegIkPairBase.h"

namespace ksys::phys {
class BoneIkSolver;
}

namespace uking::act {

class PhysBoneChainLegIk;

class GiantEnemyLegsIk : public LegIkPairBase {
    SEAD_RTTI_OVERRIDE(GiantEnemyLegsIk, LegIkPairBase)

public:
    ~GiantEnemyLegsIk() override;

private:
    bool init(sead::Heap* heap, const InitArg* arg) override;
    LegIkBase* getFirstFootIk() override;
    LegIkBase* getSecondFootIk() override;
    void reset() override;
    void calc(const sead::Matrix34f& mtx, bool on_ground, f32 speed,
              ksys::phys::SystemGroupHandler* group_handler) override;

    /* 0x48 */ sead::SafeArray<GiantEnemyFootIk, 2> mFeet;
    /* 0xf8 */ ksys::phys::BoneIkSolver* mHeightIk = nullptr;
    /* 0x100 */ PhysBoneChainLegIk* mExtraIk = nullptr;
};
KSYS_CHECK_SIZE_NX150(GiantEnemyLegsIk, 0x108);

}  // namespace uking::act
