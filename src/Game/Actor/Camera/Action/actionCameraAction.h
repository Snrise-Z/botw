#pragma once

#include "Game/Actor/Camera/actCameraAccessor.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraAction : public ksys::act::ai::Action, public uking::act::CameraAccessor {
    SEAD_RTTI_OVERRIDE(CameraAction, ksys::act::ai::Action)
public:
    explicit CameraAction(const InitArg& arg);
    ~CameraAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    u8 _30[0x8];  // 0x30
    s32 _38{};    // 0x38
    // static_param at offset 0x40
    const bool* mBowFlag_s{};  // 0x40
    u8 _48{};                  // 0x48
};

}  // namespace uking::action
