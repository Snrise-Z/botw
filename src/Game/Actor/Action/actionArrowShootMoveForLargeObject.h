#pragma once

#include "Game/Actor/Action/actionArrowShootMove.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ArrowShootMoveForLargeObject : public ArrowShootMove {
    SEAD_RTTI_OVERRIDE(ArrowShootMoveForLargeObject, ArrowShootMove)
public:
    explicit ArrowShootMoveForLargeObject(const InitArg& arg);
    ~ArrowShootMoveForLargeObject() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;
    f32 getStickOffset() override;
    bool isSpecialHitActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    void onHitSpecialActor(bool* is_hit, ksys::act::ActorLinkConstDataAccess* accessor) override;
    f32 getRayCastExtraDist() override;
    void onStick() override;

    // static_param at offset 0x150
    const float* mRayCastDist_s{};
    // static_param at offset 0x158
    sead::SafeString mCallSEKeyAtStick_s{};
    // dynamic_param at offset 0x168
    bool* mIsReInitShoot_d{};
    // 0x170: set once the sound effect for the arrow getting stuck has been emitted
    bool mIsStickSEPlayed{};
};
KSYS_CHECK_SIZE_NX150(ArrowShootMoveForLargeObject, 0x178);

}  // namespace uking::action
