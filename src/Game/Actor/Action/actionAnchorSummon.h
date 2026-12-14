#pragma once

#include <container/seadBuffer.h>
#include "Game/Actor/Action/actionStopBase.h"
#include "Game/Actor/System/actMessageSenderBroadCast.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::action {

/// Summons the actors placed at the "EnemySummonPoint" of the actor's link data and broadcasts
/// messages to them while the action is running.
class AnchorSummon : public StopBase {
    SEAD_RTTI_OVERRIDE(AnchorSummon, StopBase)
public:
    explicit AnchorSummon(const InitArg& arg);
    ~AnchorSummon() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Requests the creation of the summon actor at `pos`; `index` is its index within the
    /// proc handle buffer.
    void requestCreateSummonActor(const sead::Vector3f& pos, s32 index);

    // static_param at offset 0x30
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x40
    sead::SafeString mSummonActor_d{};
    // dynamic_param at offset 0x50
    sead::SafeString mSummonActorEquip1_d{};
    // dynamic_param at offset 0x60
    sead::SafeString mSummonActorEquip2_d{};

    // 0x70: message senders, one per summon point.
    sead::Buffer<uking::act::MessageSenderBroadCast> mSenders;
    // 0x80: handles used to create the summon actors.
    sead::Buffer<ksys::act::BaseProcHandle> mProcs;
    // 0x90: set once a summon actor has been created.
    bool mAnyActorCreated = false;
};
KSYS_CHECK_SIZE_NX150(AnchorSummon, 0x98);

}  // namespace uking::action
