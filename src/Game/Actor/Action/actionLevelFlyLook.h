#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LevelFlyLook : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LevelFlyLook, ksys::act::ai::Action)
public:
    explicit LevelFlyLook(const InitArg& arg);
    ~LevelFlyLook() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns the height the action tries to keep the actor at.
    virtual f32 getTargetHeight();
    /// Returns whether @a height, the actor's current height, has reached the target height.
    virtual bool isTargetHeightReached(f32 height);

    // static_param at offset 0x20
    const float* mHeight_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mRotSpeed_s{};
    // static_param at offset 0x38
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x40
    const float* mRotRatio_s{};
    // static_param at offset 0x48
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // Not used by any decompiled function yet.
    u8 _60[0x2c];
    // 0x8c: position of the actor when the action was entered
    sead::Vector3f mStartPos{};
    // Not used by any decompiled function yet.
    u8 _98[0x10];
};
KSYS_CHECK_SIZE_NX150(LevelFlyLook, 0xa8);

}  // namespace uking::action
