#pragma once

#include "Game/Actor/AI/behaviorInterestNeckControl.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class LookAtOwnedHorse : public InterestNeckControl {
    SEAD_RTTI_OVERRIDE(LookAtOwnedHorse, InterestNeckControl)
public:
    explicit LookAtOwnedHorse(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x58 */ u8 _58[0x10];
};
KSYS_CHECK_SIZE_NX150(LookAtOwnedHorse, 0x68);

}  // namespace uking::behavior
