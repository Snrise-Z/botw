#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class OctarockHideEscapeBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(OctarockHideEscapeBase, ksys::act::ai::Ai)
public:
    explicit OctarockHideEscapeBase(const InitArg& arg);
    ~OctarockHideEscapeBase() override;

    bool isChangeable() const override;

    /// Returns the position the actor should hide at.
    virtual sead::Vector3f* getTargetPos();

    /// Leaves the hiding child and changes to the "move" child.
    virtual void changeToMove();

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Sends a grab message to the linked actor and registers it as this actor's child,
    /// if it is currently sleeping.
    void connectSleepingLinkedActorAsChild();

    /// Grabs the connected child actor if it is sleeping and reachable.
    /// @return whether the linked actor was released.
    bool grabConnectedChildActor();

    /// Disables the contact layers that the actor should not collide with while hiding.
    void disableEntityContactLayers();

    /// Puts the connected child to sleep and makes this actor's model visible.
    void sleepCalcChildAndShowModel();

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    /* 0x40 */ ksys::act::BaseProcLink mLinkedActorLink;
    /* 0x50 */ ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(OctarockHideEscapeBase, 0x60);

}  // namespace uking::ai
