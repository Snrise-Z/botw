#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class FollowDungeonRotate : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FollowDungeonRotate, ksys::act::ai::Action)
public:
    explicit FollowDungeonRotate(const InitArg& arg);
    ~FollowDungeonRotate() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Moves the actor's main rigid body to the actor's home transform.
    virtual void applyHomeTransformToBody();

    // static_param at offset 0x20
    const bool* mIsChangeableOnEnter_s{};
    // static_param at offset 0x28
    const bool* mIsSetNoHit_s{};
};
KSYS_CHECK_SIZE_NX150(FollowDungeonRotate, 0x30);

}  // namespace uking::action
