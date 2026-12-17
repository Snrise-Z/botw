#pragma once

#include "Game/Actor/Action/actionArrowShootMove.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ArrowShootMoveWithStickOffset : public ArrowShootMove {
    SEAD_RTTI_OVERRIDE(ArrowShootMoveWithStickOffset, ArrowShootMove)
public:
    explicit ArrowShootMoveWithStickOffset(const InitArg& arg);
    ~ArrowShootMoveWithStickOffset() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    f32 getStickOffset() override;
    bool isSpecialHitActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    void onHitSpecialActor(bool* is_hit, ksys::act::ActorLinkConstDataAccess* accessor) override;
    f32 getRayCastExtraDist() override;

    // static_param at offset 0x150
    const float* mStickOffset_s{};
};
KSYS_CHECK_SIZE_NX150(ArrowShootMoveWithStickOffset, 0x158);

}  // namespace uking::action
