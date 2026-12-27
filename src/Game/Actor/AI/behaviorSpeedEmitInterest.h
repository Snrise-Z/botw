#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SpeedEmitInterest : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SpeedEmitInterest, ksys::act::ai::Behavior)
public:
    explicit SpeedEmitInterest(const InitArg& arg);
    ~SpeedEmitInterest() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mLevel{};
    /* 0x30 */ const f32* mSpeed{};
    /* 0x38 */ const bool* mIsTargetNPC{};
};
KSYS_CHECK_SIZE_NX150(SpeedEmitInterest, 0x40);

}  // namespace uking::behavior
