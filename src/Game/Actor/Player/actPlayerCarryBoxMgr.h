#pragma once

#include <heap/seadDisposer.h>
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
    };

    virtual ~PlayerCarryBoxMgr();

    void init(sead::Heap* heap);

    void handleCarryBoxEventMaybe(s32 event, ksys::act::BaseProc* actor);

    void setCarriedItemSlots(ksys::act::BaseProc* proc, CarriedItemSlots* slots);
    void getItemUiOffset(sead::Vector3f* out, s32 a, s32 b) const;
    bool isDemoActive() const;

    /* 0x038 */ u8 _38[0x300 - 0x38];
    /* 0x300 */ ksys::act::BaseProcLink mPlayerLink;
    /* 0x310 */ CarriedItemSlots* mCarriedItemSlots{};
    /* 0x318 */ u8 _318[0xa78 - 0x318];
    /* 0xa78 */ sead::TypedBitFlag<Flag> mFlags{};

private:
    int handleMessage(const ksys::Message& message) override;
    void handleAck(const ksys::MessageAck& ack) override;

    /* 0xa7c */ u8 _a7c[0xc00 - 0xa7c];
};
KSYS_CHECK_SIZE_NX150(PlayerCarryBoxMgr, 0xc00);

}  // namespace uking
