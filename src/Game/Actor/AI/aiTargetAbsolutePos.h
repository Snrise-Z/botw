#pragma once

#include "Game/Actor/AI/aiTargetActorPos.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetAbsolutePos : public TargetActorPos {
    SEAD_RTTI_OVERRIDE(TargetAbsolutePos, TargetActorPos)
public:
    explicit TargetAbsolutePos(const InitArg& arg);
    ~TargetAbsolutePos() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void getTargetPos(sead::Vector3f* pos) const override;

    // static_param at offset 0x40
    const sead::Vector3f* mTargetPos_s{};
};
KSYS_CHECK_SIZE_NX150(TargetAbsolutePos, 0x48);

}  // namespace uking::ai
