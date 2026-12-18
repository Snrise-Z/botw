#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EternalPlayerTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EternalPlayerTarget, ksys::act::ai::Ai)
public:
    explicit EternalPlayerTarget(const InitArg& arg);
    ~EternalPlayerTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    /// Makes the player the actor's enemy target and switches to the child that matches the
    /// player's state. When @a force_change is set, the child is changed even if it is already
    /// the right one.
    void setTargetAndSelectAliveStateChild(bool force_change);
};

}  // namespace uking::ai
