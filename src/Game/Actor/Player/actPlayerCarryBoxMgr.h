#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <container/seadTList.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/Player/actCarriedItemSlots.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProc;
}  // namespace ksys::act

namespace sead {
class Heap;
}  // namespace sead

namespace uking {

class CarriedItemSlots;
class CarryBoxItemSlot;

class PlayerCarryBoxMgr : public ksys::ActorMessageTransceiver::IHandler {
    // Second, not yet identified polymorphic base (an empty interface).
    u8 _10[0x18 - 0x10];
    PlayerCarryBoxMgr();
    SEAD_SINGLETON_DISPOSER(PlayerCarryBoxMgr)

public:
    enum class Flag : u32 {
        IsInactive = 1 << 0,
        IsReturningItems = 1 << 1,
        IsDemoActive = 1 << 2,
        IsPutMarkerEnabled = 1 << 3,
        IsCreatingItemActor = 1 << 4,
        IsReturningItemsToBox = 1 << 5,
        IsPutMarkerEffectVisible = 1 << 6,
        /// Set by calcPutMarkerMtx while the put marker is within range of the carried box.
        IsPutMarkerInRange = 1 << 7,
    };

    virtual ~PlayerCarryBoxMgr();

    void init(sead::Heap* heap);
    bool isInactive() const;

    void requestCreatePutItemActor(const char* name, sead::Heap* heap);
    void requestPlayerPutItem(const char* name, sead::Heap* heap);
    ksys::act::Actor* createPlayerPutCarryBox();
    void attachCarryBoxToPlayer(ksys::act::Actor* actor);
    CarryBoxItemSlot* putActorInCarryBox(ksys::act::Actor* actor);

    void setCarriedItemSlots(ksys::act::BaseProc* proc, CarriedItemSlots* slots);
    bool getCarryBoxMtx(sead::Matrix34f* out);
    s32 calcPutMarkerMtx();
    void updateCarryBoxContainer();
    s32 getNumCarryBoxItems() const;
    void updatePutMarkerEffects();

    void handleCarryBoxEventMaybe(s32 event, CarriedItemSlots* slots);
    /// Called by CarryBox once the actor it drives is confirmed to be in its normal (not carried)
    /// state. The body (0x7100664bc4) is an empty stub in the release build; only its signature is
    /// known.
    void onCarryBoxNormalMaybe(ksys::act::Actor* actor);
    void requestReturnHeldItems();
    bool removeCarriedItem(ksys::act::BaseProcLink* link);
    bool removeItemByLink(ksys::act::BaseProcLink* link, bool delete_immediately);
    f32 getItemDemoProgress(ksys::act::BaseProc* actor);

    bool isReturningItems() const { return mFlags.isOn(Flag::IsReturningItems); }
    bool isPutMarkerEnabled() const { return mFlags.isOn(Flag::IsPutMarkerEnabled); }

    /// Delay (in frames) before a launched item's collision is enabled (0x710066551c).
    s32 getItemContactDelay() const;
    ksys::act::BaseProcLink* getBoxItemActorLink(s32 index);
    ksys::act::BaseProcLink* getItemActorLink(s32 index);

    s32 getNumItems();
    s32 getNumFairyMaterials();
    s32 consumeCarriedBoxContents(ksys::act::Actor* actor,
                                  sead::Buffer<sead::FixedSafeString<64>>* names);

    void getItemPutOffset(sead::Vector3f* out, s32 num_items, s32 index);
    sead::Vector3f& getItemPutRotate(s32 index) { return mItemPutRotate[index]; }
    void getItemUiOffset(sead::Vector3f* out, s32 num_items, s32 index) const;

    void setDemoBaseMtx(const sead::Matrix34f& mtx);
    void setDemoLocAnimRootMtx(const sead::Matrix34f& mtx);
    void setDemoFairyAnimRootMtx(const sead::Matrix34f& mtx);
    void setDemoItemMtx(s32 index, const sead::Matrix34f& mtx);
    bool isDemoActive() const;
    void startCarryBoxDemo();
    void finishCarryBoxDemo();
    bool hasActiveCarryBox() const;

    f32 getRandomItemLaunchHeight(const CarryBoxItemSlot* slot);
    f32 getRandomItemLaunchGravity(const CarryBoxItemSlot* slot);
    f32 getItemLaunchHorizontalScale(const CarryBoxItemSlot* slot);

private:
    int handleMessage(const ksys::Message& message) override;
    void handleAck(const ksys::MessageAck& ack) override;

public:
    /* 0x038 */ mutable sead::CriticalSection mCriticalSection;
    /* 0x078 */ ksys::ActorMessageTransceiver mTransceiver;
    /* 0x0d0 */ f32 mDemoAngle = 0;
    /* 0x0d4 */ u32 mDemoItemFlags = 0;
    /* 0x0d8 */ sead::Matrix34f mDemoBaseMtx = sead::Matrix34f::ident;
    /* 0x108 */ sead::Matrix34f mDemoLocAnimRootMtx = sead::Matrix34f::ident;
    /* 0x138 */ sead::Matrix34f mDemoFairyAnimRootMtx = sead::Matrix34f::ident;
    /* 0x168 */ sead::SafeArray<sead::Matrix34f, 5> mItemMtxs;
    /* 0x258 */ u8 _258[0x260 - 0x258];
    /* 0x260 */ sead::Vector2f mPutMarkerScale{0.1f, 1.0f};
    /* 0x268 */ sead::Vector2f mPutMarkerAlpha{0.1f, 0.32f};
    /* 0x270 */ f32 mDemoProgress = 0;
    /* 0x274 */ sead::Vector3f mLaunchTargetPos{0.0f, 0.0f, 2.0f};
    /* 0x280 */ eft::Effect mPutMarkerOkEffect;
    /* 0x2a0 */ eft::Effect mPutMarkerNgEffect;
    /* 0x2c0 */ eft::Effect mPutMarkerAirEffect;
    /* 0x2e0 */ sead::Vector3f mPutMarkerPos = sead::Vector3f::ey;
    /* 0x2ec */ f32 mPutMarkerProgress = 0;
    /* 0x2f0 */ sead::Vector3f mPutDir = sead::Vector3f::ez;
    /* 0x300 */ ksys::act::BaseProcLink mPlayerLink;
    /* 0x310 */ CarriedItemSlots* mCarriedItemSlots = nullptr;
    /* 0x318 */ CarriedItemSlots mSlots{nullptr};
    /* 0xa78 */ sead::TypedBitFlag<Flag, sead::Atomic<u32>> mFlags{};
    /* 0xa80 */ sead::TList<CarriedItemSlots*> mInactiveSlots;
    /* 0xa98 */ sead::SafeArray<sead::SafeArray<sead::Vector3f, 5>, 5> mItemPutOffsets;
    /* 0xbc4 */ sead::SafeArray<sead::Vector3f, 5> mItemPutRotate;
};
KSYS_CHECK_SIZE_NX150(PlayerCarryBoxMgr, 0xc00);

/// Computes the matrix used to place a freshly created carry box in front of the player.
/// The original ignores @a mtx and builds the matrix from the actor's Liftable parameters.
bool calcPlayerPutCarryBoxMtx(const sead::Matrix34f& mtx, sead::Matrix34f* out,
                              ksys::act::Actor* actor);

}  // namespace uking
