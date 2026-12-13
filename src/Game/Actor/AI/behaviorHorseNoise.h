#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class HorseNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(HorseNoise, ksys::act::ai::Behavior)
public:
    explicit HorseNoise(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x48];
};
KSYS_CHECK_SIZE_NX150(HorseNoise, 0x70);

}  // namespace uking::behavior
