#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "Game/Actor/AI/aiMessageReceiverTargetNotice.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LinkageEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(LinkageEnemyNormal, EnemyNormal)
public:
    explicit LinkageEnemyNormal(const InitArg& arg);
    ~LinkageEnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Makes the current child coordinate its attacks with the received target.
    void changeToCoordinateChild(const ksys::act::BaseProcLink& target);

protected:
    void getNoticeResponse(NextState& out, s32 notice_type) override;
    void getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) override;

private:
    /* 0x3d0 */ MessageReceiverTargetNotice mNoticeReceiver;
    /* 0x418 */ u32 mNoticeState{};
};
KSYS_CHECK_SIZE_NX150(LinkageEnemyNormal, 0x420);

}  // namespace uking::ai
