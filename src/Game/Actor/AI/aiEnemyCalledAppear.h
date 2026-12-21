#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyCalledAppear : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyCalledAppear, ksys::act::ai::Ai)
public:
    explicit EnemyCalledAppear(const InitArg& arg);
    ~EnemyCalledAppear() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void calc_() override;

    /// Changes to the child that plays the appearance sequence.
    virtual void changeToAppear();
    /// Returns whether this AI is currently playing its demo.
    virtual bool isDemoPlaying();
};
KSYS_CHECK_SIZE_NX150(EnemyCalledAppear, 0x38);

}  // namespace uking::ai
