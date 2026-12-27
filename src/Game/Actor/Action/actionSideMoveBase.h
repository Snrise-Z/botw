#pragma once

#include "Game/Actor/Action/actionMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SideMoveBase : public MoveBase {
    SEAD_RTTI_OVERRIDE(SideMoveBase, MoveBase)
public:
    explicit SideMoveBase(const InitArg& arg);
    ~SideMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void getMoveDir(sead::Vector3f* out) override;

    // static_param at offset 0xe0
    const bool* mLeftMove_s{};
};
KSYS_CHECK_SIZE_NX150(SideMoveBase, 0xe8);

}  // namespace uking::action
