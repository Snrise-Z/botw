#pragma once

#include "Game/Actor/AI/behaviorTerrorBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class CanRideAnimalTerror : public TerrorBehavior {
    SEAD_RTTI_OVERRIDE(CanRideAnimalTerror, TerrorBehavior)
public:
    explicit CanRideAnimalTerror(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x158 */ u8 _158[0x18];
};
KSYS_CHECK_SIZE_NX150(CanRideAnimalTerror, 0x170);

}  // namespace uking::behavior
