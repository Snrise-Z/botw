#pragma once

#include <container/seadSafeArray.h>
#include "Game/Actor/actGolemFootIk.h"
#include "Game/Actor/actLegIkPairBase.h"

namespace uking::act {

class LegIkPair : public LegIkPairBase {
    SEAD_RTTI_OVERRIDE(LegIkPair, LegIkPairBase)

public:
    ~LegIkPair() override;

private:
    bool init(sead::Heap* heap, const InitArg* arg) override;
    LegIkBase* getFirstFootIk() override;
    LegIkBase* getSecondFootIk() override;

    /* 0x48 */ sead::SafeArray<GolemFootIk, 2> mFeet;
};
KSYS_CHECK_SIZE_NX150(LegIkPair, 0xc8);

}  // namespace uking::act
