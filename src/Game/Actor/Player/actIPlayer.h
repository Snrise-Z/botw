#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// Interface through which the rest of the game accesses the player without depending on
/// PlayerBase. Only the virtual functions decompiled so far are declared; the remaining
/// slots are kept so that the ones after them stay at the correct vtable index.
class IPlayer {
public:
    virtual ksys::act::Actor* getActorViaAccessor(ksys::act::ActorLinkConstDataAccess* accessor);
    virtual void getControllerBaseMaybeViaIPlayer();
    virtual void m2_nullViaIPlayer();
    virtual void m3_nullViaIPlayer();
    virtual void m4_nullViaIPlayer();
    virtual void getSwordNameOrDefault(sead::BufferedSafeString* out);
    virtual void getShieldNameOrDefault(sead::BufferedSafeString* out);
    virtual void getBowNameOrDefault(sead::BufferedSafeString* out);
    virtual void getArmorNameOrDefaultViaIPlayer();
    virtual ksys::act::Actor* getEquippedSwordViaIPlayer();
    virtual void m10_nullViaIPlayer();
    virtual void m11_nullViaIPlayer();
    virtual void m12_nullViaIPlayer();
    virtual void m13_nullViaIPlayer();
    virtual void m14_nullViaIPlayer();
    virtual void m15_nullViaIPlayer();
    virtual void m16_nullViaIPlayer();
    virtual void m17_nullViaIPlayer();
    virtual void m18_nullViaIPlayer();
    virtual void m19_nullViaIPlayer();
    virtual void m20_nullViaIPlayer();
    virtual void m21_nullViaIPlayer();
    virtual void m22_nullViaIPlayer();
    virtual void m23_nullViaIPlayer();
    virtual void m24_nullViaIPlayer();
    virtual void m25_nullViaIPlayer();
    virtual void m26_nullViaIPlayer();
    virtual void m27_nullViaIPlayer();
    virtual void m28_nullViaIPlayer();
    virtual void m29_nullViaIPlayer();
    virtual void m30_nullViaIPlayer();
    virtual void m31_nullViaIPlayer();
    virtual void m32_nullViaIPlayer();
    virtual void m33_nullViaIPlayer();
    virtual void m34_nullViaIPlayer();
    virtual void m35_nullViaIPlayer();
    virtual void m36_nullViaIPlayer();
    virtual void m37_nullViaIPlayer();
    virtual void m38_nullViaIPlayer();
    virtual void m39_nullViaIPlayer();
    virtual void m40_nullViaIPlayer();
    virtual void m41_nullViaIPlayer();
    virtual void m42_nullViaIPlayer();
    virtual void m43_nullViaIPlayer();
    virtual void m44_nullViaIPlayer();
    virtual void m45_nullViaIPlayer();
    virtual void m46_nullViaIPlayer();
    virtual void m47_nullViaIPlayer();
    virtual void m48_nullViaIPlayer();
    virtual void m49_nullViaIPlayer();
    virtual void m50_nullViaIPlayer();
    virtual void m51_nullViaIPlayer();
    virtual void m52_nullViaIPlayer();
    virtual void m53_nullViaIPlayer();
    virtual void m54_nullViaIPlayer();
    virtual void m55_nullViaIPlayer();
    virtual void m56_nullViaIPlayer();
    virtual void m57_nullViaIPlayer();
    virtual void m58_nullViaIPlayer();
    virtual void m59_nullViaIPlayer();
    virtual void m60_nullViaIPlayer();
    virtual void m61_nullViaIPlayer();
    virtual void m62_nullViaIPlayer();
    virtual void m63_nullViaIPlayer();
    virtual void m64_nullViaIPlayer();
    virtual void m65_nullViaIPlayer();
    virtual void m66_nullViaIPlayer();
    virtual void m67_nullViaIPlayer();
    virtual void m68_nullViaIPlayer();
    virtual void m69_nullViaIPlayer();
    virtual sead::Vector3f& getPlayerPosForPostCalc();
    /// Returns the Z pre-pass ID used for the player's model.
    virtual u16 getXluZPrePassId();
    virtual void m72_nullViaIPlayer();
    virtual void m73_nullViaIPlayer();
    virtual void m74_nullViaIPlayer();
    /// Returns the alpha used for the player's model.
    virtual f32 getXluAlpha();
    virtual void m75_nullViaIPlayer();
    virtual void m76_nullViaIPlayer();
    virtual void m77_nullViaIPlayer();
    virtual void m78_nullViaIPlayer();
    virtual void m79_nullViaIPlayer();
    virtual void m80_nullViaIPlayer();
    virtual ksys::act::Actor* getPlayer();
};

}  // namespace uking::act
