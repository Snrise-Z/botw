#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SiteBossSpearThrow : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SiteBossSpearThrow, ksys::act::ai::Ai)
public:
    explicit SiteBossSpearThrow(const InitArg& arg);
    ~SiteBossSpearThrow() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;
    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;

    /// Changes to the child that throws the spear. The child is given the handle of the spear
    /// actor if @a pass_proc_handle is set, and no handle otherwise.
    void changeToThrow(bool pass_proc_handle);

    // static_param at offset 0x38
    const int* mAttackPower_s{};
    // static_param at offset 0x40
    const int* mAtMnDamage_s{};
    // static_param at offset 0x48
    const int* mAddAttackPower_s{};
    // static_param at offset 0x50
    sead::SafeString mThrowActorName_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // 0x68
    ksys::act::BaseProcHandle mProcHandle;
    // 0x78
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(SiteBossSpearThrow, 0x88);

/// Creates the spear actor that the spear-wielding site boss throws, with its attack power scaled
/// by the number of freed Divine Beasts.
/// The body (0x71005922f4) has not been decompiled yet; only its signature is known.
void requestCreateBlightScaledAttackActor(SiteBossSpearThrow* ai);

}  // namespace uking::ai
