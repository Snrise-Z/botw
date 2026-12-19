#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiMessageSenderPriestBossFormation.h"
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

protected:
    void calc_() override;

    virtual void updateFormationPhase(uking::act::PriestBossMetaAIUnit* unit);
    virtual void notifyFormationStepFinished(uking::act::PriestBossMetaAIUnit* unit);
    virtual bool checkFormationStepFinished();
    virtual bool shouldChangeToWaitAfterStep() const;
    virtual void getFormationTargetPos(sead::Vector3f* out);
    virtual void changeToAttack();
    virtual void changeToFormationDisappear();
    virtual void changeToFormationAppear();
    virtual void changeToPreAttack();
    virtual void changeToWait();
    virtual void changeToCloneErase();
    virtual void changeToAfterAttack();

    // aitree_variable at offset 0x38
    void* mPriestBossMetaAIUnit_a{};
    // 0x40: id of the formation the boss is currently running
    s32 mFormationId = -1;
    // 0x48: reports the formation slot occupied by this actor to the boss
    MessageSenderPriestBossFormation mMessageSender;
};
KSYS_CHECK_SIZE_NX150(PriestBossFormation, 0x80);

}  // namespace uking::ai
