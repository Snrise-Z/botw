#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkAlwaysForceGetUp : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkAlwaysForceGetUp, ksys::act::ai::Action)
public:
    explicit ForkAlwaysForceGetUp(const InitArg& arg);
    ~ForkAlwaysForceGetUp() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Writes the direction the actor should get up towards to @a out.
    /// The body (0x710013b3fc) has not been decompiled yet; only its signature is known.
    void calcGetUpDir(sead::Vector3f* out);

    // aitree_variable at offset 0x20
    void* mCRBOffsetUnit_a{};
    // static_param at offset 0x28
    const float* mRotRatio_s{};
    // static_param at offset 0x30
    const float* mRotSpdMin_s{};
    // static_param at offset 0x38
    const float* mRotSpdMax_s{};
    // static_param at offset 0x40
    const bool* mIsUseCRBOffsetUnit_s{};

    // 0x48
    sead::Vector3f mDir;
    // 0x54
    sead::Matrix33f mRotMtx;
    // 0x78
    u8 _78[8];
    // 0x80
    bool mIsRotDone;
};
KSYS_CHECK_SIZE_NX150(ForkAlwaysForceGetUp, 0x88);

}  // namespace uking::action
