#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class HeightSelectTwoAction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HeightSelectTwoAction, ksys::act::ai::Ai)
public:
    explicit HeightSelectTwoAction(const InitArg& arg);
    ~HeightSelectTwoAction() override;

    bool isFailed() const override;
    bool isFinished() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void changeToInOrOutOfRangeChild();

    // static_param at offset 0x38
    const int* mSelectCheckInterval_s{};
    // static_param at offset 0x40
    const float* mHeightMin_s{};
    // static_param at offset 0x48
    const float* mHeightMax_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // 0x58
    ksys::Timer mTimer{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(HeightSelectTwoAction, 0x68);

}  // namespace uking::ai
