#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking {
class AITreeVariableBase;
}

namespace uking::act {
class PriestBossMetaAIUnit;
}

namespace uking::ai {

class PriestBoss : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PriestBoss, ksys::act::ai::Ai)
public:
    explicit PriestBoss(const InitArg& arg);
    ~PriestBoss() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    // The remaining virtuals are not decompiled yet. It keeps the slot layout of the original
    // vtable (slot 0x110) so that virtuals declared by derived classes keep their original slots.
    virtual bool shouldEnterExceptionWait();

    uking::act::PriestBossMetaAIUnit* getPriestBossMetaAIUnit();

    void setPriestBossMetaAIUnit(uking::AITreeVariableBase* unit) {
        *reinterpret_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a) = unit;
    }

protected:
    void calc_() override;

    // aitree_variable at offset 0x38
    void* mPriestBossMetaAIUnit_a{};
};

}  // namespace uking::ai
