#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class EmitGanonHalfLifeDamageSe : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(EmitGanonHalfLifeDamageSe, ksys::act::ai::Behavior)
public:
    explicit EmitGanonHalfLifeDamageSe(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;

private:
    /* 0x28 */ u8 _28[0x8];
};
KSYS_CHECK_SIZE_NX150(EmitGanonHalfLifeDamageSe, 0x30);

}  // namespace uking::behavior
