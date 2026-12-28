#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RegistedActor : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RegistedActor, ksys::act::ai::Ai)
public:
    explicit RegistedActor(const InitArg& arg);
    ~RegistedActor() override;

    bool isFailed() const override;
    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// The base selects no child. Subclasses receive the Calc count, or zero for a missing unit.
    virtual void changeToActionByNum(s32 num, ksys::act::ai::InlineParamPack* params);

    // aitree_variable at offset 0x38
    void* mRegistedActorUnit_a{};
};
KSYS_CHECK_SIZE_NX150(RegistedActor, 0x40);

}  // namespace uking::ai
