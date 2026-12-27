#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class HorseNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(HorseNoise, ksys::act::ai::Behavior)
public:
    explicit HorseNoise(const InitArg& arg);
    ~HorseNoise() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const f32* mNoiseWait{};
    /* 0x30 */ const f32* mNoiseCourbette{};
    /* 0x38 */ const f32* mNoiseDamage{};
    /* 0x40 */ const f32* mNoiseMoveShift{};
    /* 0x48 */ const f32* mNoiseMoveBack{};
    /* 0x50 */ const f32* mNoiseGear1{};
    /* 0x58 */ const f32* mNoiseGear2{};
    /* 0x60 */ const f32* mNoiseGear3{};
    /* 0x68 */ const f32* mNoiseGearTop{};
};
KSYS_CHECK_SIZE_NX150(HorseNoise, 0x70);

}  // namespace uking::behavior
