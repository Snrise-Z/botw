#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AddViewTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AddViewTarget, ksys::act::ai::Ai)
public:
    explicit AddViewTarget(const InitArg& arg);
    ~AddViewTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;

    /// Stores the position the actor's bone control should look at in @a pos.
    virtual void getViewTargetPos(sead::Vector3f* pos) const {}
};
KSYS_CHECK_SIZE_NX150(AddViewTarget, 0x38);

}  // namespace uking::ai
