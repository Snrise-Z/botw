#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace ksys::act {
class InstParamPack;
}

namespace uking::ai {

class StoneShootEnemyBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(StoneShootEnemyBattle, EnemyBattle)
public:
    explicit StoneShootEnemyBattle(const InitArg& arg);
    ~StoneShootEnemyBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    virtual void requestCreateShootActor(ksys::act::BaseProcHandle* handle,
                                         ksys::act::InstParamPack* pack);

    bool isReadyToAttack() override;
    void setAttackParams(ksys::act::ai::InlineParamPack* params) override;

protected:
    // static_param at offset 0x90
    sead::SafeString mShootItemName_s{};

    // 0xa0
    ksys::act::BaseProcHandle mHandle;
};
KSYS_CHECK_SIZE_NX150(StoneShootEnemyBattle, 0xb0);

}  // namespace uking::ai
