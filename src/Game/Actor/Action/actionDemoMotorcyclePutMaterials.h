#pragma once

#include <container/seadSafeArray.h>
#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking {
class PlayerCarryBoxMgr;
}

namespace uking::action {

class DemoMotorcyclePutMaterials : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DemoMotorcyclePutMaterials, ksys::act::ai::Action)
public:
    explicit DemoMotorcyclePutMaterials(const InitArg& arg);
    ~DemoMotorcyclePutMaterials() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Recomputes the matrices of the bones the item materials are attached to and hands them to
    /// the carry box manager.
    void updateMaterialMatrices(PlayerCarryBoxMgr* mgr, bool arg);

    // static_param at offset 0x20
    const float* mCloseSaddleFramesSincePut_s{};
    // static_param at offset 0x28
    const float* mFinishCookFramesSincePut_s{};
    // static_param at offset 0x30
    const float* mCloseSaddleFramesSincePutFairy_s{};
    // static_param at offset 0x38
    const float* mFinishCookFramesSincePutFairy_s{};

    // 0x40
    gsys::BoneAccessKey mRootKey{};
    // 0x44
    gsys::BoneAccessKey mAnimRootKey{};
    // 0x48
    gsys::BoneAccessKey mFairyAnimRootKey{};
    // 0x4c
    sead::SafeArray<gsys::BoneAccessKey, 5> mItemBoneKeys;
    // 0x60
    f32 mTimer{};
    // 0x64
    s32 mNumItems{};
    // 0x68
    s32 mNumFairyMaterials{};
};
KSYS_CHECK_SIZE_NX150(DemoMotorcyclePutMaterials, 0x70);

}  // namespace uking::action
