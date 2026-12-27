#pragma once

#include "Game/Actor/AI/behaviorInterestNeckControl.h"

namespace uking::act {
class NPC;
}

namespace uking::behavior {

class LookAtOwnedHorse : public InterestNeckControl {
    SEAD_RTTI_OVERRIDE(LookAtOwnedHorse, InterestNeckControl)
public:
    explicit LookAtOwnedHorse(const InitArg& arg);
    ~LookAtOwnedHorse() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x58 */ const f32* mDistance{};
    /* 0x60 */ uking::act::NPC* mNpc{};
};
KSYS_CHECK_SIZE_NX150(LookAtOwnedHorse, 0x68);

}  // namespace uking::behavior
