#pragma once

#include <container/seadSafeArray.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actInfoData.h"

namespace uking::ai {

class WizzrobeCombat : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WizzrobeCombat, ksys::act::ai::Ai)
public:
    explicit WizzrobeCombat(const InitArg& arg);
    ~WizzrobeCombat() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Information about an actor the Wizzrobe can summon, loaded from the Wizzrobe GParamList.
    struct SummonActorInfo {
        sead::FixedSafeString<64> mName;
        ksys::act::InfoData::InvalidLifeConditions mInvalidLifeConditions;
        bool mHasTag;
    };
    KSYS_CHECK_SIZE_NX150(SummonActorInfo, 0x270);

    s32 selectMoveHeightLevel();
    void loadSummonActorInfo();
    bool hasMissingNumberedPartActor() const;
    bool isSummonActorNearby() const;
    bool checkNearTargetWithRandomRoll();
    void changeToWeaponAttack();
    void changeToMove();
    // Inlined into enter_ in the original, where the two copies share their tail.
    KSYS_ALWAYS_INLINE void requestCreateSummonActor();

    // static_param at offset 0x38
    const int* mWeatherMagicRate_s{};
    // static_param at offset 0x40
    const int* mSummonRate_s{};
    // static_param at offset 0x48
    const int* mSummonBufferSize_s{};
    // static_param at offset 0x50
    const int* mMaxHeightLevel_s{};
    // static_param at offset 0x58
    const int* mSummonCount_s{};
    // static_param at offset 0x60
    const float* mAttackLength_s{};
    // static_param at offset 0x68
    const float* mHeightOffset_s{};
    // static_param at offset 0x70
    sead::SafeString mSummonBufferKey_s{};
    // static_param at offset 0x80
    const sead::Vector3f* mTargetOffset_s{};
    // aitree_variable at offset 0x88
    int* mSummonCount_a{};
    // aitree_variable at offset 0x90
    bool* mIsWizzrobeInBattleAreaFlag_a{};
    // 0x98
    ksys::act::BaseProcHandle mSummonHandle;
    // 0xa8: the summon actor info that is currently being summoned, if any.
    SummonActorInfo* mCurrentSummonInfo{};
    // 0xb0: at most two summon actor types can be configured.
    sead::SafeArray<SummonActorInfo, 2> mSummonActorInfos;
    // 0x590: the height level used by the move action.
    s32 mMoveHeightLevel = 0;
    // 0x594: the weather type to summon; set from the GParamList.
    s32 mMagicWeatherType = 0;
    // 0x598: how many times summoning has been retried.
    s32 mSummonRetryCount = 0;
    // 0x59c: whether weather magic was requested for this actor.
    bool mWeatherMagicRequested = false;
    // 0x59d: when set, the Wizzrobe attacks without the random chance check.
    bool mForceAttack = true;
};

}  // namespace uking::ai
