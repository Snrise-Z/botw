#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actPlayerArmorsBase.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
class MessageAck;
}  // namespace ksys

namespace ksys::act {

class Actor;

/// Manages the armor actors worn by the player.
class PlayerArmors : public MessageTransceiverTxOnly::IHandler, public PlayerArmorsBase {
public:
    explicit PlayerArmors(bool is_ui_player);
    ~PlayerArmors() override;

    void setActor(Actor* actor);

    // The following members are not decompiled yet; their parameters and semantics are inferred
    // from the call sites in uking::OnUiActorMgr.

    /// Writes the name of the armor actor in the given slot to @a out, falling back to the
    /// default name for that slot if no actor exists yet.
    void getArmorName(s32 slot, sead::FixedSafeString<32>* out);
    /// Returns the dye color of the armor actor in the given slot (callers treat -1 as "none").
    u32 getArmorDyeColor(s32 slot);
    /// Returns the "UseMantleType" of the armor actor in the upper slot (callers treat 0 as
    /// "none").
    s32 getUpperUseMantleType();
    /// Returns the "MantleType" of the armor actor in the head slot (callers treat 0 as "none").
    s32 getHeadMantleType();
    /// Returns whether the armor actor in the head slot has a mantle.
    bool hasHeadMantle();
    /// Returns whether no armor actor is currently being created.
    bool hasNoPendingArmorCreate();
    /// Handles the armor actors whose creation request has completed.
    void updateCreatedArmors();
    /// Requests creating the armor actor for the given slot; @a mark_pending is forwarded from
    /// the caller and selects whether the slot is remembered as pending.
    void requestCreateArmor(s32 slot, const char* name, u32 dye_color, sead::Heap* heap,
                            bool mark_pending);

    /// Returns the link to the armor actor in the given slot (0: head, 1: upper, 2: lower).
    BaseProcLink& getLink(s32 index) { return mLinks[index]; }

    /// Deletes every armor actor and resets the associated links.
    void reset();

    bool hasAncientPowUpEffect();
    bool hasWakeWindArmorEffect();

    /// Sends a refresh message to the head, upper and lower armor actors.
    void refreshArmorActors();

private:
    void handleAck(const MessageAck& ack) override;

    // 0x10
    BaseProcLink mLinks[6];
    // 0x70
    BaseProcHandle mHandles[6];
    /// Bitmask of the slots whose armor actor creation request is still pending (one bit per slot).
    // 0xd0
    u8 mPendingCreateSlots = 0;
    // 0xd8
    MessageTransceiverTxOnly mTransceiver;
    // 0x128
    Actor* mActor = nullptr;
    // 0x130
    bool mIsUiPlayer;
    // 0x131
    bool mHeadArmorClothCollidable = false;
    // 0x132
    bool mNeedsModelMaterialGroupUpdate = false;
    // 0x133
    u8 _133 = 0;
    /// Feature bits of the armor series the player is wearing, filled in by
    /// ksys::act::getArmorSetFlags().
    // 0x134
    u32 mArmorSetFlags = 0;
    // 0x138
    sead::FixedSafeString<32> mSeriesType{sead::SafeString::cEmptyString};
};
KSYS_CHECK_SIZE_NX150(PlayerArmors, 0x170);

}  // namespace ksys::act
