#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

class PriestBossBlowoffDamageSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PriestBossBlowoffDamageSelect, ksys::act::ai::Ai)
public:
    explicit PriestBossBlowoffDamageSelect(const InitArg& arg);
    ~PriestBossBlowoffDamageSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Changes to the child that plays the reaction the boss was knocked down by, or to the
    /// stagger reaction if the actor has no damage manager.
    void changeToBlowoffDamageChild();
    /// Changes to the "down" child that matches the actor's current character state.
    void changeToBlowoffDownChild() {
        if (auto* controller = mActor->getCharacterController())
            changeChild(controller->getState() == 0 ? "接地ダウン" : "浮遊ダウン");
        else
            changeChild("接地ダウン");
    }

    // 0x38: damage type reported by the actor's damage manager, or -1 if there is none.
    s32 mDamageType = -1;
    // 0x3c: reaction type reported by the actor's damage manager, or -1 if there is none.
    s32 mReactionType = -1;
    // 0x40: name of the actor that caused the damage, or "none" if it is unknown.
    sead::SafeString mAttackerName{"none"};
};
KSYS_CHECK_SIZE_NX150(PriestBossBlowoffDamageSelect, 0x50);

}  // namespace uking::ai
