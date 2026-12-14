#pragma once

#include "Game/Actor/AI/aiRememberMesOneActorEnemyRoot.h"
#include "Game/Actor/System/actMessageSenderBroadCast.h"
#include "Game/Actor/actMessageSenderEnemyNotice.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinShooterJuniorAzitoRoot : public RememberMesOneActorEnemyRoot {
    SEAD_RTTI_OVERRIDE(AssassinShooterJuniorAzitoRoot, RememberMesOneActorEnemyRoot)
public:
    explicit AssassinShooterJuniorAzitoRoot(const InitArg& arg);
    ~AssassinShooterJuniorAzitoRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Sends a broadcast message to the actors linked to the actor. Only actors whose unit config
    /// name matches @a name receive the message; if @a name is null every linked actor does.
    void sendMessageToPreActorsByUnitConfigName(const char* name);

    /* 0x238 */ uking::act::MessageSenderBroadCast mBroadCast;
    /* 0x268 */ uking::act::MessageSenderEnemyNotice mEnemyNotice;
};
KSYS_CHECK_SIZE_NX150(AssassinShooterJuniorAzitoRoot, 0x2c0);

}  // namespace uking::ai
