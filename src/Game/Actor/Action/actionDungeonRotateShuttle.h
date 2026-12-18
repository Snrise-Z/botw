#pragma once

#include "Game/Actor/Action/actionDungeonRotateBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DungeonRotateShuttle : public DungeonRotateBase {
    SEAD_RTTI_OVERRIDE(DungeonRotateShuttle, DungeonRotateBase)
public:
    explicit DungeonRotateShuttle(const InitArg& arg);
    ~DungeonRotateShuttle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0xc8
    const int* mRotDir_s{};
    // map_unit_param at offset 0xd0
    const float* mTiltAngle_m{};
    // 0xd8
    f32 mTargetRotRad{};
};
KSYS_CHECK_SIZE_NX150(DungeonRotateShuttle, 0xe0);

}  // namespace uking::action
