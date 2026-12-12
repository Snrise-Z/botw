#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyWaitViewItem : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyWaitViewItem, ksys::act::ai::Ai)
public:
    explicit EnemyWaitViewItem(const InitArg& arg);
    ~EnemyWaitViewItem() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Selects the reaction child that matches the target actor's current state. When @a force is
    /// set, the child is changed even if it already matches.
    void selectReactionChild(bool force);

    void changeToGathering();
    void changeToDejected();
    void changeToGaze();
    void changeToJeer();

    // Unknown virtuals; overridden by derived classes (vtable slots 34-36).
    virtual void m34() {}
    virtual void m35() {}
    virtual void m36() {}

    // dynamic_param at offset 0x38
    ksys::act::BaseProcLink* mTargetActor_d{};
};
KSYS_CHECK_SIZE_NX150(EnemyWaitViewItem, 0x40);

}  // namespace uking::ai
