#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class CreateActorInAreaBasic : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(CreateActorInAreaBasic, ksys::act::ai::Action)
public:
    explicit CreateActorInAreaBasic(const InitArg& arg);
    ~CreateActorInAreaBasic() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void updateCreateActor();
    virtual void getCreateBasePos(sead::Vector3f* pos);
    virtual bool isCreateFinished();

    // static_param at offset 0x20
    const int* mCreateBasePosNum_s{};
    // static_param at offset 0x28
    const float* mCreateNewActorIntervalFirst_s{};
    // static_param at offset 0x30
    const float* mCreateNewActorInterval_s{};
    // static_param at offset 0x38
    const float* mCreateContinueTime_s{};
    // static_param at offset 0x40
    const float* mAfterWaitTime_s{};
    // static_param at offset 0x48
    const bool* mIsAllowCreateNoSafeArea_s{};
    // static_param at offset 0x50
    sead::SafeString mCreateActorName_s{};
    // static_param at offset 0x60
    const sead::Vector3f* mBaseOffset_s{};
    // static_param at offset 0x68
    const sead::Vector3f* mCreateRandArea_s{};
    // static_param at offset 0x70
    const sead::Vector3f* mProhibitedCreateArea_s{};

    // handles for the actors that are being created
    ksys::act::BaseProcHandle mHandle1;  // 0x78
    ksys::act::BaseProcHandle mHandle2;  // 0x88
    ksys::act::BaseProcHandle mHandle3;  // 0x98

    ksys::Timer mIntervalTimer;   // 0xa8
    ksys::Timer mContinueTimer;   // 0xb4
    ksys::Timer mAfterWaitTimer;  // 0xc0
    ksys::Timer mCreateTimer;     // 0xcc
    f32 mCreateInterval{};        // 0xd8
    s32 mCreateCount{};           // 0xdc
};
KSYS_CHECK_SIZE_NX150(CreateActorInAreaBasic, 0xe0);

}  // namespace uking::action
