#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetActorPos : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TargetActorPos, ksys::act::ai::Ai)
public:
    explicit TargetActorPos(const InitArg& arg);
    ~TargetActorPos() override;

    bool isFailed() const override;
    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    virtual bool isCurrentChildChangeable();
    virtual void getTargetPos(sead::Vector3f* pos) const = 0;

    // static_param at offset 0x38
    const bool* mOnEnterOnly_s{};
};
KSYS_CHECK_SIZE_NX150(TargetActorPos, 0x40);

}  // namespace uking::ai
