#pragma once

#include <container/seadTList.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProc;
}  // namespace ksys::act

namespace ksys::phys {
class ContactPointInfo;
class RigidBody;
class SphereParam;
class SystemGroupHandler;
}  // namespace ksys::phys

namespace sead {
class Heap;
}  // namespace sead

namespace uking {

class CarriedItemSlots;

/// A single slot in which an actor carrying a box item can be placed.
class CarryBoxItemSlot : public ksys::act::ActorBind {
    SEAD_RTTI_OVERRIDE(CarryBoxItemSlot, ksys::act::ActorBind)
public:
    enum class Flag : u32 {
        /// The slot has been released and cannot be used again.
        Released = 1 << 0,
        /// The slot is laid out for the UI (menu) instead of the game world.
        IsMenu = 1 << 1,
        /// The slot's body was removed from the physics world.
        BodyRemovedFromWorld = 1 << 2,
        IsFairy = 1 << 3,
        IsTypeInsect = 1 << 5,
        /// The slot is emitting the "Cooking" effect while a carry box demo is active.
        IsCookingEffectActive = 1 << 6,
        /// The actor attached to this slot should be deleted.
        DeleteLater = 1 << 7,
        PutScatter = 1 << 8,
        PutAndFly = 1 << 9,
    };

    CarryBoxItemSlot();
    ~CarryBoxItemSlot() override;

    void init(CarriedItemSlots* slots, s32 index, bool is_menu,
              ksys::phys::SystemGroupHandler* system_group_handler, sead::Heap* heap);

    void setActor(ksys::act::Actor* actor, bool is_menu, s32 index);
    void attachActor(ksys::act::Actor* actor);
    void detachActor(ksys::act::Actor* actor);

    void removeBodyFromWorld();
    bool finalizeBodyAndIsFree();
    void release(bool delete_actor);
    void releaseAndDeleteActor(bool delete_immediately);

    bool isActor(ksys::act::BaseProc* proc) const;
    bool isActorLink(const ksys::act::BaseProcLink& link) const;

    bool hasSameActorName(const ksys::act::Actor* actor);
    bool hasSameActorNameAsLink(const ksys::act::BaseProcLink& link);

    /// Writes the name of the actor attached to this slot to @p out, truncated to fit.
    bool getActorName(sead::FixedSafeString<64>* out);

    bool isFairy() const { return mFlags.isOn(Flag::IsFairy); }
    bool isTypeInsect() const { return mFlags.isOn(Flag::IsTypeInsect); }
    bool isPutScatter() const { return mFlags.isOn(Flag::PutScatter); }

    ksys::phys::RigidBody* getActorBody() const { return mActorBody; }
    const sead::Matrix34f& getMtx() const { return mMtx; }
    ksys::phys::ContactPointInfo* getBodyContactPointInfo() const { return mBodyContactPointInfo; }

    void resetTimeSinceLaunch() { mTimeSinceLaunch = 0.0f; }

    f32 getDemoStartTime() const { return mDemoStartTime; }
    f32 getDemoDuration() const { return mDemoDuration; }

    s32 getDemoIndex() const { return mDemoIndex; }
    void setDemoIndex(s32 index) { mDemoIndex = index; }
    sead::Quatf& getDemoQuat() { return mDemoQuat; }
    const sead::Quatf& getDemoQuat() const { return mDemoQuat; }
    sead::Vector3f& getDemoOffset() { return mDemoOffset; }
    const sead::Vector3f& getDemoOffset() const { return mDemoOffset; }

    s32 getIndex() const { return mIndex; }
    void setIndex(s32 index) { mIndex = index; }

    ksys::act::BaseProcLink* getActorLink() { return &mLink; }

    void startDemo();
    void sleepActor();
    void wakeActor();

    void updateItemActor(ksys::act::Actor* actor);
    bool update(ksys::act::Actor* actor);

    void getBodyTransform(sead::Matrix34f* out);
    void getBodyPosAndRot(sead::Vector3f* out_pos, sead::Quatf* out_rot);

    ksys::phys::RigidBody* getBody() const { return mBody; }

private:
    /* 0x28 */ sead::TypedBitFlag<Flag> mFlags;
    /* 0x30 */ ksys::act::BaseProcLink mLink;
    /* 0x40 */ sead::TListNode<ksys::phys::RigidBody*>* mBodyNode = nullptr;
    /* 0x48 */ ksys::phys::RigidBody* mBody = nullptr;
    /* 0x50 */ ksys::phys::ContactPointInfo* mBodyContactPointInfo = nullptr;
    /* 0x58 */ ksys::phys::RigidBody* mActorBody = nullptr;
    /* 0x60 */ ksys::phys::ContactPointInfo* mActorContactPointInfo = nullptr;
    /* 0x68 */ s32 mIndex = -1;
    /* 0x6c */ s32 mDemoIndex = -1;
    /* 0x70 */ f32 mDemoStartTime = 10.0f;
    /* 0x74 */ f32 mDemoDuration = 1.0f;
    /* 0x78 */ sead::Quatf mDemoQuat{1.0f, 0.0f, 0.0f, 0.0f};
    /* 0x88 */ sead::Vector3f mDemoOffset = sead::Vector3f::zero;
    /* 0x94 */ f32 mScale = 1.0f;
    /* 0x98 */ eft::Effect mEffect;
    /* 0xb8 */ f32 mGravityScale = 1.0f;
    /* 0xbc */ f32 mDemoProgress = 0.0f;
    /* 0xc0 */ f32 mRadius = 1.0f;
    /* 0xc4 */ f32 mItemScale = 1.0f;
    /* 0xc8 */ sead::Vector3f mCenter = sead::Vector3f::zero;
    /* 0xd8 */ ksys::act::BaseProcLink mLink2;
    /* 0xe8 */ sead::Matrix34f mMtx = sead::Matrix34f::ident;
    /* 0x118 */ CarriedItemSlots* mCarriedItemSlots = nullptr;
    /* 0x120 */ f32 mTimeSinceLaunch = 0.0f;
    /* 0x124 */ u32 _124 = 0;
};
KSYS_CHECK_SIZE_NX150(CarryBoxItemSlot, 0x128);

}  // namespace uking
