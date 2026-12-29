#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class PosControl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PosControl, ksys::act::ai::Behavior)
public:
    explicit PosControl(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const f32* mImpulse{};
};
KSYS_CHECK_SIZE_NX150(PosControl, 0x30);

}  // namespace uking::behavior
