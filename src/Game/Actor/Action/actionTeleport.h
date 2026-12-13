#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionTeleportBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class Teleport : public TeleportBase {
    SEAD_RTTI_OVERRIDE(Teleport, TeleportBase)
public:
    explicit Teleport(const InitArg& arg);
    ~Teleport() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    sead::Vector3f* getTeleportPos() override;
    void updateTeleportPos() override;

protected:
    void calc_() override;

    // static_param at offset 0x78
    const float* mDistXZ_s{};
    // static_param at offset 0x80
    const float* mDistY_s{};
    // 0x88: the position the actor is teleported to, relative to the target.
    sead::Vector3f mTeleportPos = sead::Vector3f::zero;
    // 0x94: offset from the target position where the actor appears.
    sead::Vector3f mOffset = sead::Vector3f::zero;
};

}  // namespace uking::action
