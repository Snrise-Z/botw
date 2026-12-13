#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class ElevatorBaseEmitPassingSe : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ElevatorBaseEmitPassingSe, ksys::act::ai::Behavior)
public:
    explicit ElevatorBaseEmitPassingSe(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;

private:
    /* 0x28 */ u8 _28[0x8];
};
KSYS_CHECK_SIZE_NX150(ElevatorBaseEmitPassingSe, 0x30);

}  // namespace uking::behavior
