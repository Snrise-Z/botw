#pragma once

#include <container/seadSafeArray.h>
#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DemoCookPotCook : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DemoCookPotCook, ksys::act::ai::Action)
public:
    explicit DemoCookPotCook(const InitArg& arg);
    ~DemoCookPotCook() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Recomputes the matrices of the bones that the cooking demo is bound to and hands them to
    /// the carry box manager.
    void updateCookBoneMtxs();

    // static_param at offset 0x20
    const int* mMaterialTargetBone_s{};
    // static_param at offset 0x28
    const int* mFairyTargetBone_s{};
    // dynamic_param at offset 0x30
    bool* mIsSuccess_d{};
    // aitree_variable at offset 0x38
    void* mCurrentCookResultHolder_a{};

    /// Cooking demo phase: 0 = nothing played yet, 1 = pre-cooking animation playing,
    /// 2 = cooking animation playing, 3 = finished (the carry box demo has been ended).
    // 0x40
    s32 mPhase{};
    // 0x48
    gsys::BoneAccessKeyEx mRootKey;
    // 0x80
    gsys::BoneAccessKeyEx mAnimRootKey;
    // 0xb8
    gsys::BoneAccessKeyEx mFairyAnimRootKey;
    // 0xf0
    sead::SafeArray<gsys::BoneAccessKeyEx, 5> mItemBoneKeys;
    // 0x208
    s32 mNumItems{};
    // 0x20c
    s32 mNumFairyMaterials{};
    /// Whether the dish in the cook result holder is a critical success; read on enter.
    // 0x210
    bool mIsCrit{};
};
KSYS_CHECK_SIZE_NX150(DemoCookPotCook, 0x218);

}  // namespace uking::action
