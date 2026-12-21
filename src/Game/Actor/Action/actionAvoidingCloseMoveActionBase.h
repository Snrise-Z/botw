#pragma once

#include "Game/Actor/Action/actionAvoidingCloseMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class AvoidingCloseMoveActionBase : public AvoidingCloseMoveBase {
    SEAD_RTTI_OVERRIDE(AvoidingCloseMoveActionBase, AvoidingCloseMoveBase)
public:
    explicit AvoidingCloseMoveActionBase(const InitArg& arg);
    ~AvoidingCloseMoveActionBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    bool moveCharacterController(f32 target_dist, ksys::phys::CharacterController* cc,
                                 const sead::Vector3f& dir) override;

    // 0x98
    ksys::VFRValue mMoveSpeed{};
};

}  // namespace uking::action
