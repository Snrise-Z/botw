#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SandwormNavSearchWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SandwormNavSearchWait, ksys::act::ai::Ai)
public:
    explicit SandwormNavSearchWait(const InitArg& arg);
    ~SandwormNavSearchWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    void changeToMoveChild();

    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(SandwormNavSearchWait, 0x40);

}  // namespace uking::ai
