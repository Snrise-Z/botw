#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::ai {

class BalloonPlantNormal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BalloonPlantNormal, ksys::act::ai::Ai)
public:
    explicit BalloonPlantNormal(const InitArg& arg);
    ~BalloonPlantNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void createRopeActor();
    void changeToParasitizeChild();
    void findAttachTargetBelow();
    [[gnu::noinline]] bool checkAttachTarget();

    // static_param at offset 0x38
    const float* mRopeLength_s{};
    // static_param at offset 0x40
    sead::SafeString mRopeActorName_s{};
    // 0x50
    ksys::act::BaseProcHandle mRopeActorHandle;
    // dynamic_param at offset 0x60
    sead::FixedSafeString<64> mConnectRigidName_d;
    // dynamic_param at offset 0xb8
    sead::Vector3f mConnectRigidOffset;
    // 0xc4
    bool mAttached{};
    // 0xc8
    u32 mAttachTargetId{};
};
KSYS_CHECK_SIZE_NX150(BalloonPlantNormal, 0xd0);

}  // namespace uking::ai
