#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include "Game/Actor/AI/aiCapturedActorRoot.h"

namespace ksys::res {
class GParamListObjectFish;
}

namespace uking::ai {

class FishRoot : public CapturedActorRoot {
    SEAD_RTTI_OVERRIDE(FishRoot, CapturedActorRoot)
public:
    explicit FishRoot(const InitArg& arg);
    ~FishRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    bool shouldFlee() override;
    bool shouldChangeToDeath() override;
    bool shouldDeleteAfterFlee() override;
    void changeToNormal() override;
    void changeToFlee() override;
    void changeToDeath() override;
    void changeToOnGround() override;

    /// One node of the fish's spine and tail chain. The last node has no bone of its own.
    struct BoneNode {
        ~BoneNode() {
            if (key.isValid())
                key.remove();
        }

        void init(const ksys::res::GParamListObjectFish* params, gsys::Model* model,
                  const sead::SafeString& name, s32 index);

        gsys::BoneAccessKeyEx key;
        sead::FixedSafeString<32> bone_name;
        sead::Matrix34f world_mtx = sead::Matrix34f::ident;
        sead::Matrix34f local_mtx = sead::Matrix34f::ident;
        sead::Vector3f velocity{0.0f, 0.0f, 0.0f};
        f32 restore_speed_rate = 0.5f;
        f32 limit_angle = sead::Mathf::deg2rad(60.0f);
        f32 length;
    };
    KSYS_CHECK_SIZE_NX150(BoneNode, 0xe8);

    // static_param at offset 0xf8
    const float* mInWaterDepth_s{};
    // static_param at offset 0x100
    const float* mOnGroundDepth_s{};
    // static_param at offset 0x108
    const float* mNextJumpTimeBase_s{};
    // static_param at offset 0x110
    const float* mNextJumpTimeRand_s{};
    // static_param at offset 0x118
    const float* mAllowReturnThreatDist_s{};
    // static_param at offset 0x120
    const float* mFrameUntilOutOfWater_s{};
    // static_param at offset 0x128
    const float* mDistRunFromPlayerOnReturn_s{};
    // static_param at offset 0x130
    const float* mIgnoreFoodBase_s{};
    // static_param at offset 0x138
    const float* mIgnoreFoodRand_s{};
    // static_param at offset 0x140
    const float* mIgnoreFoodAfterSuccessBase_s{};
    // static_param at offset 0x148
    const float* mIgnoreFoodAfterSuccessRand_s{};
};

}  // namespace uking::ai
