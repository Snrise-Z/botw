#pragma once

#include "Game/Actor/Action/actionHoverPredictVacuumShoot.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PreductVacuumBurstShoot : public HoverPredictVacuumShoot {
    SEAD_RTTI_OVERRIDE(PreductVacuumBurstShoot, HoverPredictVacuumShoot)
public:
    explicit PreductVacuumBurstShoot(const InitArg& arg);
    ~PreductVacuumBurstShoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void shootVacuumedParts(const sead::Vector3f& target_pos) override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x138
    const float* mBulletOffset_s{};
    // static_param at offset 0x140
    sead::SafeString mPartsKey2_s{};
    // static_param at offset 0x150
    sead::SafeString mPartsKey3_s{};
    // 0x160: index of the parts actor that is fired next.
    s32 mPartsIndex{};
    // 0x164: number of parts actors that can be fired.
    s32 mPartsCount{};
};
KSYS_CHECK_SIZE_NX150(PreductVacuumBurstShoot, 0x168);

}  // namespace uking::action
