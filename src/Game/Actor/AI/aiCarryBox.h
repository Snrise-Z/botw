#pragma once

#include "Game/Actor/AI/aiMessageReceiverGrab.h"
#include "Game/Actor/Player/actCarriedItemSlots.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace ksys::act {
class Actor;
}

namespace ksys::phys {
class RigidBody;
}

namespace uking::ai {

class CarryBox : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CarryBox, ksys::act::ai::Ai)
public:
    explicit CarryBox(const InitArg& arg);
    ~CarryBox() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool updateForPreDelete() override;
    bool hasUpdateForPreDeleteCb() override { return true; }

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

private:
    /// Registered as the contact callback of the carry box body; the carry box must not interact
    /// with the Master Cycle Zero.
    class ContactCallback : public ksys::phys::ContactPointInfo::ContactCallback {
    public:
        bool invoke(ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
                    const ksys::phys::ContactPointInfo::Event& event) override;
    };
    KSYS_CHECK_SIZE_NX150(ContactCallback, 0x8);

    /// Moves the carry box body so that it rests on the contact point that is currently recorded.
    void placeCarryBoxAtContactPoint(ksys::phys::RigidBody* body,
                                     ksys::phys::ContactPointInfo* info, bool has_contact);
    /// Releases the box's items and tells the manager when the actor has to go back to the
    /// "normal" child, and switches the child when the actor is being carried instead.
    /// @param info unused by the original code (the contact point info of @a body is used).
    void changeToCarriedOrNormalChild(ksys::phys::RigidBody* body,
                                      ksys::phys::ContactPointInfo* info, bool has_contact);
    /// Releases the box's items, tells the manager that the box is no longer held and subscribes
    /// the box body to the ground contact layers.
    void spillItemsAndSubscribeGroundContacts(ksys::phys::RigidBody* body, bool has_contact);
    /// Clears the attachment clients and the grab message receiver, then switches to the
    /// "所持" (held) child.
    void changeToHeldChild(ksys::act::Actor* actor);

    /* 0x38 */ MessageReceiverGrab mGrab;
    /// Set once the manager has been told that the actor is in its normal state.
    /* 0x78 */ bool mIsNormalStateNotified{};
    /// Set once the box's item bodies have been released.
    /* 0x79 */ bool mItemsLaunched{};
    /// Set once the manager has been told that the box is no longer held.
    /* 0x7a */ bool mIsReleaseNotified{};
    /// Number of frames spent waiting in the state handled by changeToCarriedOrNormalChild.
    /* 0x7c */ s32 mNumFramesInState{};
    /* 0x80 */ CarriedItemSlots mSlots;
    /* 0x7e0 */ ContactCallback mContactCallback;
};
KSYS_CHECK_SIZE_NX150(CarryBox, 0x7e8);

}  // namespace uking::ai
