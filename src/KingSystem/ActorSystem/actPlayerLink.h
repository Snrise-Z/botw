#pragma once

#include <prim/seadSafeString.h>

namespace sead {
class ControllerBase;
}

namespace ksys::act {

class ActorLinkConstDataAccess;

/// Interface used to access the player actor from systems that must not depend on the player
/// classes. The concrete implementation is provided by the player actor; only the virtuals used by
/// other subsystems are named here, the remaining ones are unknown for now.
class PlayerLink {
public:
    virtual bool getActorViaAccessor(ActorLinkConstDataAccess* accessor);

    /// Returns the controller the player's input is read from, or null if there is none.
    virtual sead::ControllerBase* getControllerBaseMaybe();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void getSwordNameOrDefault(sead::BufferedSafeString* out);
    virtual void getShieldNameOrDefault(sead::BufferedSafeString* out);
    virtual void getBowNameOrDefault(sead::BufferedSafeString* out);
    virtual void getArmorNameOrDefault(s32 slot, sead::BufferedSafeString* out);
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();

    virtual bool isRiding() const;
    virtual bool isDashing() const;
    virtual bool isAirborneAction() const;
    /// Returns whether the player is standing on ground that allows an event to start.
    virtual bool isGroundForEvent() const;
};

}  // namespace ksys::act
