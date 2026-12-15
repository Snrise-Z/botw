#pragma once

#include <prim/seadSafeString.h>

namespace sead {
class ControllerBase;
}

namespace ksys::act {

class Actor;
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

    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();
    virtual void m43();
    virtual void m44();
    virtual void m45();
    virtual void m46();
    virtual void m47();
    virtual void m48();
    virtual void m49();
    virtual void m50();
    virtual void m51();
    virtual void m52();
    virtual void m53();
    virtual void m54();
    virtual void m55();
    virtual void m56();
    virtual void m57();
    virtual void m58();
    virtual void m59();
    virtual void m60();
    virtual void m61();
    virtual void m62();
    virtual void m63();
    virtual void m64();
    virtual void m65();
    virtual void m66();
    virtual void m67();
    virtual void m68();
    virtual void m69();
    virtual void m70();
    virtual void m71();
    virtual void m72();
    virtual void m73();
    virtual void m74();
    virtual void m75();
    virtual void m76();
    virtual void m77();
    virtual void m78();
    virtual void m79();
    virtual void m80();
    virtual void m81();

    /// Returns the player actor, or null if it no longer exists.
    virtual Actor* getPlayer();
};

}  // namespace ksys::act
