#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "Game/Actor/actActorPool.h"
#include "Game/Actor/actGanonBeastGrudgeMarkMgr.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkFourFootActorLustGrass : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkFourFootActorLustGrass, ksys::act::ai::Action)
public:
    explicit ForkFourFootActorLustGrass(const InitArg& arg);
    ~ForkFourFootActorLustGrass() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool hasUpdateForPreDeleteCb() override;
    bool updateForPreDelete() override;

protected:
    void calc_() override;

    // aitree_variable at offset 0x20
    void* mGanonBeastGrudgeMarkMgr_a{};
    // static_param at offset 0x28
    const float* mMaxRadius_s{};
    // static_param at offset 0x30
    const float* mMinRadius_s{};
    // static_param at offset 0x38
    const float* mRadSpd_s{};
    // static_param at offset 0x40
    sead::SafeString mNode1Name_s{};
    // static_param at offset 0x50
    sead::SafeString mNode2Name_s{};
    // static_param at offset 0x60
    sead::SafeString mNode3Name_s{};
    // static_param at offset 0x70
    sead::SafeString mNode4Name_s{};
    // static_param at offset 0x80
    const sead::Vector3f* mWorldOffset_s{};
    // 0x88
    uking::GanonBeastGrudgeMarkMgr mGrudgeMarkMgr;
    // 0x90
    uking::act::ActorPool mActorPool;
    // 0xa0
    sead::Vector4f mRadii;
    // 0xb0
    gsys::BoneAccessKeyEx mNode1Handle;
    // 0xe8
    gsys::BoneAccessKeyEx mNode2Handle;
    // 0x120
    gsys::BoneAccessKeyEx mNode3Handle;
    // 0x158
    gsys::BoneAccessKeyEx mNode4Handle;
    // 0x190
    s32 mNodeIndices[4];
    /// Bit mask of the animation events that the actor's AS has fired: a named event sets the bit
    /// of its leading digit, while an unnamed first event sets bit 0.
    // 0x1a0
    u8 mEventFlags = 0;
};
KSYS_CHECK_SIZE_NX150(ForkFourFootActorLustGrass, 0x1a8);

}  // namespace uking::action
