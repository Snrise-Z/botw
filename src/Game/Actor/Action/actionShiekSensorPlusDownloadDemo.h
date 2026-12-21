#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ShiekSensorPlusDownloadDemo : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ShiekSensorPlusDownloadDemo, ksys::act::ai::Action)
public:
    explicit ShiekSensorPlusDownloadDemo(const InitArg& arg);
    ~ShiekSensorPlusDownloadDemo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    bool* mIsPlayerClose_d{};
    // 0x28
    /// 0 until the demo has been started, 1 while waiting for the map screen to finish.
    s32 mState = 0;
};

}  // namespace uking::action
