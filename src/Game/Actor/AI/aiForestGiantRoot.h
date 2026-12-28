#pragma once

#include <container/seadSafeArray.h>
#include "Game/Actor/AI/aiEnemyRoot.h"
#include "Game/Actor/AI/aiGiantHeavyBodyContactCallback.h"
#include "Game/Actor/AI/aiGiantHeavyBodyOrLayerContactCallback.h"
#include "Game/Actor/actGiantNecklaceUnit.h"

namespace uking::ai {

class ForestGiantRoot : public EnemyRoot {
    SEAD_RTTI_OVERRIDE(ForestGiantRoot, EnemyRoot)
public:
    explicit ForestGiantRoot(const InitArg& arg);
    ~ForestGiantRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool handleAck_(const ksys::MessageAck& ack) override;
    bool shouldChangeToReaction() override;
    void changeToReaction() override;

private:
    void deleteWeakPointPartsActors();

    /* 0x1d8 */ const bool* mIsDamageToEnemy_s{};
    /* 0x1e0 */ sead::SafeArray<sead::SafeString, 4> mWeakPointNodes;
    /* 0x220 */ bool* mIgnoreGiantArmorCondition_a{};
    /* 0x228 */ void* mGiantNecklaceUnit_a{};
    /* 0x230 */ act::GiantNecklaceUnit mNecklace;
    /* 0x538 */ GiantHeavyBodyContactCallback mDynamicBodyContact;
    /* 0x548 */ GiantHeavyBodyOrLayerContactCallback mBodyContact;
    /* 0x558 */ u8 mEquippedWeaponMask{};
    /* 0x559 */ u8 mRigidBodyFlags = 0xff;
};
KSYS_CHECK_SIZE_NX150(ForestGiantRoot, 0x560);

}  // namespace uking::ai
