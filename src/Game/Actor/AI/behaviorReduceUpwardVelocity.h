#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class ReduceUpwardVelocity : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ReduceUpwardVelocity, ksys::act::ai::Behavior)
public:
    explicit ReduceUpwardVelocity(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x10];
};
KSYS_CHECK_SIZE_NX150(ReduceUpwardVelocity, 0x38);

}  // namespace uking::behavior
