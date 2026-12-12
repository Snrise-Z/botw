#pragma once

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// Interface through which the rest of the game accesses the player without depending on
/// PlayerBase. Only the virtual functions decompiled so far are declared.
class IPlayer {
public:
    virtual ksys::act::Actor* getActorViaAccessor(ksys::act::ActorLinkConstDataAccess* accessor);
    virtual void getControllerBaseMaybeViaIPlayer();
    virtual void m2_nullViaIPlayer();
    virtual void m3_nullViaIPlayer();
    virtual void m4_nullViaIPlayer();
    virtual void m5_nullViaIPlayer();
    virtual void m6_nullViaIPlayer();
    virtual void m7_nullViaIPlayer();
    virtual void getArmorNameOrDefaultViaIPlayer();
    virtual ksys::act::Actor* getEquippedSwordViaIPlayer();
};

}  // namespace uking::act
