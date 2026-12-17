#pragma once

#include "Game/Actor/Action/actionNoticeTurn.h"
#include "Game/Actor/actTemporaryMotionTypeOrGravityChanger.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class HoverNoticeTurn : public NoticeTurn {
    SEAD_RTTI_OVERRIDE(HoverNoticeTurn, NoticeTurn)
public:
    explicit HoverNoticeTurn(const InitArg& arg);
    ~HoverNoticeTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void updateVelocity() override;

    // 0x80
    uking::act::TemporaryMotionTypeOrGravityChanger mChanger{};
};
KSYS_CHECK_SIZE_NX150(HoverNoticeTurn, 0x90);

}  // namespace uking::action
