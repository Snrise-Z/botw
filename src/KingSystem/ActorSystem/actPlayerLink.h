#pragma once

namespace ksys::act {

class ActorLinkConstDataAccess;

/// Interface used to access the player actor from systems that must not depend on the player classes.
/// The concrete implementation is provided by the player actor; only the virtuals used by other
/// subsystems are named here, the remaining ones are unknown for now.
class PlayerLink {
public:
    virtual bool getActorViaAccessor(ActorLinkConstDataAccess* accessor);

    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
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
};

}  // namespace ksys::act
