#pragma once

#include "Game/Actor/Action/actionMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PriestBossSideMove : public MoveBase {
    SEAD_RTTI_OVERRIDE(PriestBossSideMove, MoveBase)
public:
    explicit PriestBossSideMove(const InitArg& arg);
    ~PriestBossSideMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void getMoveDir(sead::Vector3f* out) override;

    // static_param at offset 0xe0
    const int* mRotDir_s{};
    // static_param at offset 0xe8
    const bool* mIsIgnoreSame_s{};
    // static_param at offset 0xf0
    sead::SafeString mASName_s{};
    // 0x100: the direction the boss moves in; 0 turns it left, 2 turns it right
    s32 mRotDir = 1;
};

}  // namespace uking::action
