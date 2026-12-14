#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace ksys::act {
class InstParamPack;
}

namespace uking::ai {

class MagicBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(MagicBattle, EnemyBattle)
public:
    explicit MagicBattle(const InitArg& arg);
    ~MagicBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    virtual void setupMagicCreateParams(sead::FixedSafeString<32>& name,
                                        ksys::act::InstParamPack& pack);
    virtual bool canChangeToMagicAttack();

    void changeToMagicAttackChild();

protected:
    // static_param at offset 0x90
    const int* mEnlargeTime_s{};
    // static_param at offset 0x98
    const int* mMagicPer_s{};
    // static_param at offset 0xa0
    const int* mAttackPowDirect_s{};
    // static_param at offset 0xa8
    const float* mAttackRatio_s{};
    // static_param at offset 0xb0
    const float* mBreathSize_s{};
    // static_param at offset 0xb8
    sead::SafeString mMagicName_s{};

    // 0xc8
    ksys::act::BaseProcHandle mHandle;
    // 0xd8
    bool mIsMagicAttack{};
};
KSYS_CHECK_SIZE_NX150(MagicBattle, 0xe0);

}  // namespace uking::ai
