#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class CreateActorWithTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CreateActorWithTarget, ksys::act::ai::Ai)
public:
    explicit CreateActorWithTarget(const InitArg& arg);
    ~CreateActorWithTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void updateCreateActor();
    void addTargetPosCreateParams(ksys::act::InstParamPack* params, const sead::Vector3f& pos);
    virtual sead::Vector3f getTargetPos() const;
    virtual bool shouldFinish();
    virtual void onActorCreated(ksys::act::BaseProcHandle* handle);

    // static_param at offset 0x38
    const int* mCreateNewActorInterval_s{};
    // static_param at offset 0x40
    const int* mCreateBasePosNum_s{};
    // static_param at offset 0x48
    const float* mCreateContinueTime_s{};
    // static_param at offset 0x50
    const float* mAfterWaitTime_s{};
    // static_param at offset 0x58
    const bool* mIsAllowCreateNoSafeArea_s{};
    // static_param at offset 0x60
    const bool* mIsRotateTargetDir_s{};
    // static_param at offset 0x68
    sead::SafeString mCreateActorName_s{};
    // static_param at offset 0x78
    const sead::Vector3f* mBaseOffset_s{};
    // static_param at offset 0x80
    const sead::Vector3f* mCreateRandArea_s{};
    // static_param at offset 0x88
    const sead::Vector3f* mProhibitedCreateArea_s{};
    // dynamic_param at offset 0x90
    sead::Vector3f* mTargetPos_d{};

    // Timer until the next creation attempt.
    ksys::Timer mIntervalTimer;  // 0x98
    // How long the AI should keep creating actors for.
    ksys::Timer mContinueTimer;  // 0xa4
    // How long to wait for the created actors before finishing.
    ksys::Timer mAfterWaitTimer;  // 0xb0

    // handles for the actors that are being created
    ksys::act::BaseProcHandle mHandle1;  // 0xc0
    ksys::act::BaseProcHandle mHandle2;  // 0xd0
    ksys::act::BaseProcHandle mHandle3;  // 0xe0

    s32 mCreateCount{};        // 0xf0
    f32 mCreateInterval{};     // 0xf4
    ksys::Timer mCreateTimer;  // 0xf8
};
KSYS_CHECK_SIZE_NX150(CreateActorWithTarget, 0x108);

}  // namespace uking::ai
