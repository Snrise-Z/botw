#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBoneCopyActorBind.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProcLink;
class PlayerArmors;
}  // namespace ksys::act

namespace gsys {
class Model;
}  // namespace gsys

namespace uking::action {
class ArmorBindNodeAction;
}

namespace uking::act {

class ArmorBase;

/// Returns the actor wearing @a armor, or null if the armor is not worn.
ksys::act::Actor* getArmorWearerActor(ArmorBase* armor);

/// Returns whether any of the weapon guide flags ("Guide_Attack", "Guide_Bow", "Guide_Shield")
/// is currently set.
bool isAnyWeaponGuideFlagSet();

/// Returns whether an event is currently running.
bool isEventActive();

/// Syncs @a armor's animation with the actor wearing it.
void syncArmorASWithWearer(ArmorBase* armor);

/// Makes @a armor's upper mantle materials follow the actor wearing it.
void updateArmorUpperMantMaterials(ArmorBase* armor);

/// Updates the "extra hidden" state of @a armor from the actor wearing it.
void updateArmorExtraHiddenFlagMaybe(ArmorBase* armor);

/// Base class for the armor actors ("ArmorHead", "ArmorUpper", "ArmorLower", "ArmorExtra2").
class ArmorBase : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(ArmorBase, ksys::act::Actor)
    friend class uking::action::ArmorBindNodeAction;

public:
    explicit ArmorBase(const ksys::act::BaseProc::CreateArg& arg);
    ~ArmorBase() override;

    ksys::act::BaseProc::InitResult init_() override;
    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) override;

    ksys::act::Actor* getAttachedActor() override;

    void onEnterCalcInit() override;
    void preCalc() override;
    void calc() override;
    void postCalc() override;
    int getCalcTiming() override;
    bool isVisible() override;
    ksys::act::Chemical* getChemicalStuff() override;

    /// Syncs this armor's model and effects with the actor wearing it.
    virtual void syncWithWearer();

    /// Applies the material animation frame pointed to by @a requestedFrame as this armor's
    /// dye colour.
    void applyDyeColor(const s32* requestedFrame);

protected:
    /// The actor wearing this armor; the link is kept even while the wearer is asleep.
    /* 0x840 */ ksys::act::BaseProcLink mWearerLink;
    /// The wearer's armor slots, used to look up the armor this actor replaces.
    /* 0x850 */ ksys::act::PlayerArmors* mPlayerArmors = nullptr;
    /// Material animation frame used as the dye colour; -1 when no dye colour is applied.
    /* 0x858 */ s32 mMaterialAnmFrame = -1;
    /// Dye colour that has been requested but not applied yet.
    /* 0x85c */ s32 mRequestedMaterialAnmFrame = -1;
    /// Whether the dye colour may change at runtime ("EnableDynamicColorChange").
    /* 0x860 */ bool mEnableDynamicColorChange = false;
    /// Whether the belt material ("Mt_Belt_B") is visible.
    /* 0x861 */ bool mBeltVisible = false;
    /* 0x868 */ sead::CriticalSection mCriticalSection;
    /* 0x8a8 */ u8 mDyeColorIndex = 0xff;
    /* 0x8b0 */ ksys::act::BoneCopyActorBind mBoneCopyActorBind;
    /* 0x8f8 */ ksys::act::ModelBindInfo mModelBindInfo;
    /// Name of the actor this armor mirrors; only used by "ArmorExtra2".
    /* 0x998 */ sead::SafeString mOwnerName;
};
KSYS_CHECK_SIZE_NX150(ArmorBase, 0x9a8);

}  // namespace uking::act
