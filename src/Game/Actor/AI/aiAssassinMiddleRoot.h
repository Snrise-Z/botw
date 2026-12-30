#pragma once

#include "Game/Actor/AI/aiEnemyRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinMiddleRoot : public EnemyRoot {
    SEAD_RTTI_OVERRIDE(AssassinMiddleRoot, EnemyRoot)
public:
    explicit AssassinMiddleRoot(const InitArg& arg);
    ~AssassinMiddleRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void updateSilentKillAttClients() override;

protected:
    // static_param at offset 0x1d8
    const int* mPodModelUnitIdx_s{};
    // static_param at offset 0x1e0
    sead::SafeString mPodNodeName_s{};
    // static_param at offset 0x1f0
    sead::SafeString mMagicUsePartsName_s{};
    // static_param at offset 0x200
    const sead::Vector3f* mSheathOffset_s{};
    // The remaining AssassinMiddleRoot members are not decompiled yet. This region only keeps the
    // layout of derived classes correct.
    /* 0x208 */ u8 _208[0x138];
};
KSYS_CHECK_SIZE_NX150(AssassinMiddleRoot, 0x340);

}  // namespace uking::ai
