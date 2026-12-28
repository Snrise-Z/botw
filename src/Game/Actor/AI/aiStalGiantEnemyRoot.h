#pragma once

#include "Game/Actor/AI/aiStalEnemyRoot.h"
#include "Game/Actor/actBonePairLink.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StalGiantEnemyRoot : public StalEnemyRoot {
    SEAD_RTTI_OVERRIDE(StalGiantEnemyRoot, StalEnemyRoot)
public:
    /// Links a pair of bones of the giant stal.
    struct HookBoneLink {
        sead::SafeString mName;                // 0x00
        u64 _10 = 0;                           // 0x10
        s32 _18 = -1;                          // 0x18
        sead::FixedSafeString<64> mBoneName0;  // 0x20
        sead::FixedSafeString<64> mBoneName1;  // 0x78
        // HookBase follows the world transform of HookPos.
        act::BonePairLink mBonePairLink;  // 0xd0
    };
    KSYS_CHECK_SIZE_NX150(HookBoneLink, 0x180);

    explicit StalGiantEnemyRoot(const InitArg& arg);
    ~StalGiantEnemyRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

private:
    void deleteWeakPointActors();

protected:
    // static_param at offset 0x7c0
    sead::SafeString mActorNameChin_s{};
    // static_param at offset 0x7d0
    sead::SafeString mActorNameRib1_s{};
    // static_param at offset 0x7e0
    sead::SafeString mActorNameRib2_s{};
    // static_param at offset 0x7f0
    sead::SafeString mActorNameRib3_s{};
    // static_param at offset 0x800
    sead::SafeString mActorNameRib4_s{};
    // static_param at offset 0x810
    const bool* mIsDamageToEnemy_s{};
};

}  // namespace uking::ai
