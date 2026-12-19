#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::act {
class PriestBossMetaAIUnit;
}

namespace uking::ai {

class PriestBossFormation : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PriestBossFormation, ksys::act::ai::Ai)
public:
    explicit PriestBossFormation(const InitArg& arg);
    ~PriestBossFormation() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

    // The virtuals below have not been decompiled yet. They are declared so that the overrides
    // in the derived classes land on the same vtable slots as in the original.
    virtual void updateFormationPhase(uking::act::PriestBossMetaAIUnit* unit);
    virtual void notifyFormationStepFinished(uking::act::PriestBossMetaAIUnit* unit);
    virtual bool checkFormationStepFinished();
    virtual bool shouldChangeToWaitAfterStep();
    virtual void getFormationTargetPos(sead::Vector3f* out);
    virtual void changeToAttack();
    virtual void changeToFormationDisappear();
    virtual void changeToFormationAppear();
    virtual void changeToPreAttack();
    virtual void changeToWait();
    virtual void changeToCloneErase();
    virtual void changeToAfterAttack();

protected:
    void calc_() override;

    // aitree_variable at offset 0x38
    void* mPriestBossMetaAIUnit_a{};
    // The formation state and the formation message sender that follow the AI tree variable have
    // not been modelled yet.
    u8 _40[0x80 - 0x40];  // 0x40
};
KSYS_CHECK_SIZE_NX150(PriestBossFormation, 0x80);

}  // namespace uking::ai
