#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkAnimDriveFreeMoving : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkAnimDriveFreeMoving, ksys::act::ai::Action)
public:
    explicit ForkAnimDriveFreeMoving(const InitArg& arg);
    ~ForkAnimDriveFreeMoving() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // 0x20
    /// The bone the AS list is attached to while the animation drives the actor's motion.
    /// This class has no TargetBone param, so the field is never set; enter_ always sees an empty
    /// name.
    sead::SafeString mTargetBone{};
    // 0x30
    /// Whether this action attached the AS list to mTargetBone and therefore has to detach it
    /// again on leave.
    bool mIsBoneAttached{};
};
KSYS_CHECK_SIZE_NX150(ForkAnimDriveFreeMoving, 0x38);

}  // namespace uking::action
