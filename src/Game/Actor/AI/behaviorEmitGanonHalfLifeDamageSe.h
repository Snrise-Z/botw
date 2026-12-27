#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class EmitGanonHalfLifeDamageSe : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(EmitGanonHalfLifeDamageSe, ksys::act::ai::Behavior)
public:
    explicit EmitGanonHalfLifeDamageSe(const InitArg& arg);
    ~EmitGanonHalfLifeDamageSe() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ bool mWasAtHalfLife{};
};
KSYS_CHECK_SIZE_NX150(EmitGanonHalfLifeDamageSe, 0x30);

}  // namespace uking::behavior
