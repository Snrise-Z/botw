#pragma once

#include "Game/Actor/Action/actionBalloonBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class Balloon : public BalloonBase {
    SEAD_RTTI_OVERRIDE(Balloon, BalloonBase)
public:
    explicit Balloon(const InitArg& arg);
    ~Balloon() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void setupRopeContactLayers(ksys::phys::RigidBody* ropeBody, ksys::phys::RigidBody* hungBody,
                                ksys::act::RopeBase* ropeActor) override;

    bool createRopeActor();

    // static_param at offset 0xf0
    const float* mLength_s{};
    // static_param at offset 0xf8
    sead::SafeString mRopeActorName_s{};
    // map_unit_param at offset 0x108
    const sead::Vector3f* mRopeHungActOffset_m{};
    // 0x110
    ksys::act::RopeBase* mRopeActor{};
    // 0x118
    ksys::act::BaseProcLink mRopeLink;
};

}  // namespace uking::action
