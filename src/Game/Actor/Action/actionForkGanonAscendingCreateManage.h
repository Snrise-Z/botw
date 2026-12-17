#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionMessageReceiverCreateAtMtx.h"
#include "Game/Actor/actActorPool.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Manages the pool of actors created by this action.
///
/// init_() creates the pool for the actor type named by the "CreateGrudgeName" parameter, up to
/// "MaxNum" entries. When a create-at-matrix message arrives, handleMessage_() places one entry of
/// the pool at the matrix that came with the message, and calc_() keeps updating the placement of
/// the pool's entries. leave_() resets every entry; the pool itself is deleted before the actor is
/// deleted.
class ForkGanonAscendingCreateManage : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkGanonAscendingCreateManage, ksys::act::ai::Action)
public:
    explicit ForkGanonAscendingCreateManage(const InitArg& arg);
    ~ForkGanonAscendingCreateManage() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool handleMessage_(const ksys::Message& message) override;
    bool hasUpdateForPreDeleteCb() override;
    bool updateForPreDelete() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mMaxNum_s{};
    // static_param at offset 0x28
    sead::SafeString mCreateGrudgeName_s{};
    // 0x38
    uking::act::ActorPool mActorPool;
    // 0x48
    MessageReceiverCreateAtMtx mReceiver;
    // 0xb0: word after the receiver that no function of this class reads; the constructor only
    // zero-initialises it, so its purpose is unknown.
    s32 _b0{};
};
KSYS_CHECK_SIZE_NX150(ForkGanonAscendingCreateManage, 0xb8);

}  // namespace uking::action
