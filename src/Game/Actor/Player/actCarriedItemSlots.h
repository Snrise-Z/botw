#pragma once

#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <container/seadTList.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/Player/actCarryBoxItemSlot.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelAccessKey.h"

namespace gsys {
class Model;
}  // namespace gsys

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::act {
class Actor;
class BaseProc;
}  // namespace ksys::act

namespace ksys::phys {
class RigidBody;
class SystemGroupHandler;
}  // namespace ksys::phys

namespace uking {

/// Extra offset (y, z) applied to an item's local position when it is attached to the UI player's
/// bone. It has not been identified in the original binary yet; it is only read by
/// CarriedItemSlots::calcItemMtxOnUiActor.
extern sead::Vector2f sUiCarriedItemBoneOffset;

/// Manages the slots in which carried items can be placed.
class CarriedItemSlots : public sead::TListNode<CarriedItemSlots*> {
public:
    enum class Flag : u32 {
        /// The item bodies of the slots have been launched.
        IsLaunched = 1 << 0,
        /// The slots are laid out for the UI (menu) instead of the game world.
        IsMenu = 1 << 1,
    };

    explicit CarriedItemSlots(ksys::act::BaseProc* proc);
    virtual ~CarriedItemSlots();

    void init(sead::Heap* heap, bool is_menu);
    void requestCreatePlayerPutItemActor(const char* name, sead::Heap* heap);
    bool updatePendingItemActors();
    bool calcItemMtxOnUiActor(sead::Matrix34f* out, s32 index);
    CarryBoxItemSlot* attachActorToSlot(ksys::act::Actor* actor);
    void sleepItemActors();
    void wakeItemActors();
    void removeItemBodiesFromWorld();
    void clearItems(bool delete_actor);
    bool deleteBoxActorIfAllSlotsFree();
    bool areAllSlotsFree();
    bool calcItemMtx(sead::Matrix34f* out, s32 index);
    bool calcItemMtxForDemo(sead::Matrix34f* out, s32 index);
    bool isInActiveCarryBoxDemo() const;
    /// Returns whether the player carry box manager has an active player and these slots are the
    /// slots it is currently managing. The body (0x710065f954) has not been decompiled yet; only
    /// its signature is known.
    bool isHeldByPlayer() const;

    s32 getNumItems();
    s32 getNumFairyItems();

    void setLaunchTargetPos(const sead::Vector3f& pos) { mLaunchTargetPos = pos; }

    void getItemPutRotate(sead::Vector3f* out, s32 index);
    void getItemPutOffset(sead::Vector3f* out, s32 index);

    bool removeItemByLink(ksys::act::BaseProcLink* link, bool delete_immediately);
    bool removeItemActor(ksys::act::Actor* actor);

    ksys::act::BaseProcLink* getItemActorLink(s32 index);
    s32 getItemActorNames(ksys::act::Actor* actor, sead::Buffer<sead::FixedSafeString<64>>* names);
    CarryBoxItemSlot* getUsedSlot(s32 index) { return mUsedSlots[index]; }

    bool isLaunched() const { return mFlags.isOn(Flag::IsLaunched); }

    void startItemsDemo();
    f32 getItemDemoProgress(ksys::act::BaseProc* actor, f32 time);

    void launchItemBodiesTowardTarget(ksys::phys::RigidBody* box_body, bool is_menu);

    // Not part of this batch (declared for completeness).
    bool calcItemMtxForGame(sead::Matrix34f* out, s32 index);

    /// Scales @a value by the player carry box's gravity scale (0x710065f1f0).
    f32 calcItemScale(f32 value);

private:
    /* 0x28 */ sead::CriticalSection mCriticalSection;
    /* 0x68 */ sead::TypedBitFlag<Flag> mFlags{};
    /* 0x6c */ s32 mPendingCount = 0;
    /* 0x70 */ CarryBoxItemSlot mSlots[5];
    /* 0x638 */ sead::FixedPtrArray<CarryBoxItemSlot, 5> mUsedSlots;
    /* 0x670 */ sead::FixedPtrArray<CarryBoxItemSlot, 5> mFreeSlots;
    /* 0x6a8 */ ksys::phys::SystemGroupHandler* mSystemGroupHandler;
    /* 0x6b0 */ ksys::phys::SystemGroupHandler* mSystemGroupHandler2;
    /* 0x6b8 */ sead::SafeArray<ksys::act::BaseProcHandle, 5> mPendingHandles;
    /* 0x708 */ ksys::act::BaseProcLink mBoxActorLink;
    /* 0x718 */ sead::Vector3f mLaunchTargetPos = sead::Vector3f::zero;
    /* 0x728 */ gsys::BoneAccessKeyEx mBoneAccessKey;
};
KSYS_CHECK_SIZE_NX150(CarriedItemSlots, 0x760);

}  // namespace uking
