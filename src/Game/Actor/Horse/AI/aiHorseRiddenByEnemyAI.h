#pragma once

#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace uking::ai {

class HorseRiddenByEnemyAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseRiddenByEnemyAI, ksys::act::ai::Ai)
public:
    explicit HorseRiddenByEnemyAI(const InitArg& arg);
    ~HorseRiddenByEnemyAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

protected:
    /// User data attached to the "move to" and "turn" messages sent by the rider.
    struct TargetPosMessage {
        sead::CriticalSection lock;  // 0x00
        sead::Vector3f target;       // 0x40
    };

    /// User data attached to the "charge" and "chase" messages sent by the rider.
    struct TargetActorMessage {
        sead::CriticalSection lock;      // 0x00
        ksys::act::BaseProcLink target;  // 0x40
        f32 distance;                    // 0x50
    };

    // static_param at offset 0x38
    const float* mAngryASPeriods_s{};
    // static_param at offset 0x40
    const float* mFramesRetryNormalActionAtFailed_s{};

    // 0x48: transceiver of the actor that last sent a command to this AI.
    ksys::MesTransceiverId mMsgSource;
    // 0x60: actor the "charge" command is aimed at.
    ksys::act::BaseProcLink mTargetActorLink;
    // 0x70
    f32 mAngryTimer = 0;
    // 0x74
    f32 mRetryTimer = 0;
    // 0x78: the constructor and enter_ clear this flag, but no decompiled function reads it,
    // so its purpose is unknown; kept to preserve the class layout.
    bool _78{};
};
KSYS_CHECK_SIZE_NX150(HorseRiddenByEnemyAI, 0x80);

}  // namespace uking::ai
