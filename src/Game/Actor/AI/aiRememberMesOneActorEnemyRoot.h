#pragma once

#include "Game/Actor/AI/aiEnemyRoot.h"
#include "Game/Actor/AI/aiMessageReceiverBroadCast.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RememberMesOneActorEnemyRoot : public EnemyRoot {
    SEAD_RTTI_OVERRIDE(RememberMesOneActorEnemyRoot, EnemyRoot)
public:
    explicit RememberMesOneActorEnemyRoot(const InitArg& arg);
    ~RememberMesOneActorEnemyRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    // static_param at offset 0x1d8
    sead::SafeString mRememberKey_s{};
    // 0x1e8
    MessageReceiverBroadCast mReceiver;
};
KSYS_CHECK_SIZE_NX150(RememberMesOneActorEnemyRoot, 0x238);

}  // namespace uking::ai
