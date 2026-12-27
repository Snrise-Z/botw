#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class ElevatorBaseEmitPassingSe : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ElevatorBaseEmitPassingSe, ksys::act::ai::Behavior)
public:
    explicit ElevatorBaseEmitPassingSe(const InitArg& arg);
    ~ElevatorBaseEmitPassingSe() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    bool isPlayerInside() const;

    /* 0x28 */ bool mPlayerInside{};
};
KSYS_CHECK_SIZE_NX150(ElevatorBaseEmitPassingSe, 0x30);

}  // namespace uking::behavior
