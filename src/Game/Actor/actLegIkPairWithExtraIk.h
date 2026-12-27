#pragma once

#include <container/seadSafeArray.h>
#include "Game/Actor/actGolemFootIk.h"
#include "Game/Actor/actLegIkPairBase.h"

namespace uking::act {

class PhysBoneChainLegIk;

/// Also adjusts the common parent of the two legs.
class LegIkPairWithExtraIk : public LegIkPairBase {
    SEAD_RTTI_OVERRIDE(LegIkPairWithExtraIk, LegIkPairBase)

public:
    ~LegIkPairWithExtraIk() override;

private:
    bool init(sead::Heap* heap, const InitArg* arg) override;
    LegIkBase* getFirstFootIk() override;
    LegIkBase* getSecondFootIk() override;
    void reset() override;
    void calc(const sead::Matrix34f& mtx, bool on_ground, f32 speed,
              ksys::phys::SystemGroupHandler* group_handler) override;

    /* 0x48 */ sead::SafeArray<GolemFootIk, 2> mFeet;
    /* 0xc8 */ PhysBoneChainLegIk* mExtraIk = nullptr;
};
KSYS_CHECK_SIZE_NX150(LegIkPairWithExtraIk, 0xd0);

}  // namespace uking::act
