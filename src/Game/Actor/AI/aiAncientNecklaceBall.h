#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/AI/aiMessageReceiverDropNecklacePart.h"
#include "Game/Actor/AI/aiMessageSenderDropNecklacePart.h"
#include "Game/Actor/AI/aiPlayASSwitch.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class AncientNecklaceBall : public PlayASSwitch {
    SEAD_RTTI_OVERRIDE(AncientNecklaceBall, PlayASSwitch)
public:
    explicit AncientNecklaceBall(const InitArg& arg);
    ~AncientNecklaceBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void changeToInitialChild() override;
    bool isNormalState() const override;
    void onGrabbed() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Puts the main body into the water contact layer, makes it kinematic and adds the actor's
    /// chemical body to the world so that the ball floats instead of falling.
    void enableWaterPhysicsBodies();
    /// Resets the main body to its initial parameters (maximum angular velocity, dynamic motion
    /// type, actor position and a velocity clamped to 10 m/s) and adds the actor's chemical body to
    /// the world. @a assign_system_group_handlers also restores the physics handlers of the
    /// instance.
    void resetPhysics(bool assign_system_group_handlers);

    // static_param at offset 0x100
    const float* mLandNoiseLevel_s{};
    // map_unit_param at offset 0x108
    const int* mGrabNodeIndex_m{};
    // map_unit_param at offset 0x110
    sead::SafeString mGiantNecklaceActiveSaveFlag_m{};
    // 0x120: counts down the time the ball is allowed to stay in the air; while it is positive
    // the ball is kept out of the physics world.
    ksys::Timer mTimer;
    // 0x12c: the main rigid body's max angular velocity when the AI was initialised.
    f32 mInitialMaxAngularVelocity{};
    // 0x130: a link that is only constructed and destroyed together with the AI; no other code
    // in the binary reads or writes it, so its purpose is unknown.
    ksys::act::BaseProcLink _130{};
    // 0x140: tells the actor that holds the necklace to drop the ball.
    MessageSenderDropNecklacePart mDropSender;
    // 0x170: receives the message that tells this actor to drop the ball.
    MessageReceiverDropNecklacePart mDropReceiver;
    // 0x1b8: the constructor zeroes this word and no other code in the binary reads or writes it.
    u32 _1b8{};
    // 0x1bc: padding; no code in the binary touches these bytes.
    u8 _1bc[4];
};
KSYS_CHECK_SIZE_NX150(AncientNecklaceBall, 0x1c0);

}  // namespace uking::ai
