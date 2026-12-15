#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::action {

class ForkDisableContact : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkDisableContact, ksys::act::ai::Action)
public:
    explicit ForkDisableContact(const InitArg& arg);
    ~ForkDisableContact() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Whether the contacts of the actor may be (re-)enabled this frame.
    virtual bool shouldEnableContacts() const = 0;
    /// Whether the disabled contacts should stay disabled this frame.
    virtual bool shouldKeepContactsEnabled() const = 0;

    struct Body {
        ksys::phys::RigidBody* mRigidBody{};  // 0x00
        bool mDisabled{true};                 // 0x08
    };

    sead::SafeString mRigidBodyName[5];  // 0x20
    // static_param at offset 0x70
    const int* mRecoverDelayTimeMin_s{};  // 0x70
    Body mBodies[5];                      // 0x78
    ksys::Timer mTimer;                   // 0xc8

private:
    /// Returns whether a contact with @a other is a reason to keep the contact layers enabled.
    /// Contacts with the terrain and with water are ignored for that purpose.
    static bool isContactWithActor(ksys::phys::RigidBody* body, ksys::phys::RigidBody* other);

    /// (Re-)enables the contact layers of every body of the actor.
    void enableContacts();
    /// Disables the contact layers of every body that is not in contact with another actor.
    void disableContacts();
    /// Disables the contact layers of every body that is not disabled yet.
    void disableActorContactLayers();
};
KSYS_CHECK_SIZE_NX150(ForkDisableContact, 0xd8);

}  // namespace uking::action
