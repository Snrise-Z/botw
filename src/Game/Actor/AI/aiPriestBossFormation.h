#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiMessageSenderPriestBossFormation.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Drives one clone of the Priest Boss's formation through the phases the meta AI unit's search
/// assigns to its slot.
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
    /// The formation phases. These are the search slot states of the boss's search that the
    /// formation reacts to.
    enum : s32 {
        /// The clones are being made to disappear.
        PhaseDisappear = 1,
        /// The clones are appearing in the formation.
        PhaseAppear = 2,
        /// The clones prepare their attack.
        PhasePreAttack = 3,
        /// The clones attack.
        PhaseAttack = 4,
        /// The clones are erased.
        PhaseCloneErase = 5,
        /// The clones still have to clean up after their attack.
        PhaseAfterAttack = 6,
        /// The formation is done and its AI finishes.
        PhaseFinished = 7,
    };

    void calc_() override;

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

    void setContactNoneOrEnableNPCLayer(bool set_contact_none);
    s32 getUnitNumber();

    /// Returns the meta AI unit this formation belongs to, or nullptr if there is none.
    uking::act::PriestBossMetaAIUnit* getMetaAIUnit() const {
        return sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
            *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a));
    }

private:
    // aitree_variable at offset 0x38
    void* mPriestBossMetaAIUnit_a{};
    // 0x40: the formation id this AI was last entered for
    s32 mFormationId = -1;
    // 0x44: the search slot state of the formation, i.e. the current formation phase
    s32 mFormationPhase = 0;
    // 0x48: tells the meta AI unit which formation slot finished a step
    MessageSenderPriestBossFormation mMessageSender;
};
KSYS_CHECK_SIZE_NX150(PriestBossFormation, 0x80);

}  // namespace uking::ai
