#pragma once

#include <math/seadVector.h>

#include "Game/Actor/AI/aiTargetActorPos.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetKnockBackBasePos : public TargetActorPos {
    SEAD_RTTI_OVERRIDE(TargetKnockBackBasePos, TargetActorPos)
public:
    explicit TargetKnockBackBasePos(const InitArg& arg);
    ~TargetKnockBackBasePos() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void getTargetPos(sead::Vector3f* pos) const override;

    // The position the actor is knocked back to.
    /* 0x40 */ sead::Vector3f mTargetPos{};
};
KSYS_CHECK_SIZE_NX150(TargetKnockBackBasePos, 0x50);

}  // namespace uking::ai
