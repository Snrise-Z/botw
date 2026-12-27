#pragma once

#include "Game/Actor/Action/actionMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SlideMoveViewTarget : public MoveBase {
    SEAD_RTTI_OVERRIDE(SlideMoveViewTarget, MoveBase)
public:
    explicit SlideMoveViewTarget(const InitArg& arg);
    ~SlideMoveViewTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void getMoveDir(sead::Vector3f* out) override;
    void rotateToMoveDir(ksys::phys::CharacterController* controller,
                         const sead::Vector3f& dir) override;

    // static_param at offset 0xe0
    sead::SafeString mASName_s{};

private:
    void updateASTurnAngleToTarget();
};
KSYS_CHECK_SIZE_NX150(SlideMoveViewTarget, 0xf0);

}  // namespace uking::action
