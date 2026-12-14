#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}  // namespace ksys::act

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
        /// Set by calcPutMarkerMtx while the put marker is within range of the carried box.
        IsPutMarkerInRange = 1 << 7,
    };

    virtual ~PlayerCarryBoxMgr();

    void init(sead::Heap* heap);

    void handleCarryBoxEventMaybe(s32 event, CarriedItemSlots* slots);

    void setCarriedItemSlots(ksys::act::BaseProc* proc, CarriedItemSlots* slots);
    void getItemPutOffset(sead::Vector3f* out, s32 num_items, s32 index);
    sead::Vector3f& getItemPutRotate(s32 index) { return mItemPutRotate[index]; }
    void getItemUiOffset(sead::Vector3f* out, s32 a, s32 b) const;
    bool isDemoActive() const;
    f32 getRandomItemLaunchHeight(const CarryBoxItemSlot* slot);
    f32 getRandomItemLaunchGravity(const CarryBoxItemSlot* slot);
    f32 getItemLaunchHorizontalScale(const CarryBoxItemSlot* slot);

    /* 0x038 */ u8 _38[0xd0 - 0x38];
    /* 0x0d0 */ f32 mDemoAngle;
    /* 0x0d4 */ u32 mDemoItemFlags;
    /* 0x0d8 */ sead::Matrix34f mDemoBaseMtx;
    /* 0x108 */ sead::Matrix34f mDemoLocAnimRootMtx;
    /* 0x138 */ sead::Matrix34f mDemoFairyAnimRootMtx;
    /* 0x168 */ sead::SafeArray<sead::Matrix34f, 5> mItemMtxs;
    /* 0x258 */ u8 _258[0x300 - 0x258];
    /* 0x300 */ ksys::act::BaseProcLink mPlayerLink;
    /* 0x310 */ CarriedItemSlots* mCarriedItemSlots{};
    /* 0x318 */ u8 _318[0xa78 - 0x318];
    /* 0xa78 */ sead::TypedBitFlag<Flag> mFlags{};

private:
    int handleMessage(const ksys::Message& message) override;
    void handleAck(const ksys::MessageAck& ack) override;

    /* 0xa7c */ u8 _a7c[0xbc4 - 0xa7c];
    /* 0xbc4 */ sead::SafeArray<sead::Vector3f, 5> mItemPutRotate;
};
KSYS_CHECK_SIZE_NX150(PlayerCarryBoxMgr, 0xc00);

}  // namespace uking
