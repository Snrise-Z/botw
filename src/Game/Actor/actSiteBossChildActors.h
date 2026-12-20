#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::map {
class Rail;
}  // namespace ksys::map

namespace uking {

/// Manages the child device actors that a site boss spawns.
class SiteBossChildActors {
public:
    /// The number of child device slots managed by a site boss.
    static constexpr s32 cNumChildDevices = 0x14;
    /// The number of arrow rain child actors a site boss can spawn.
    static constexpr s32 cNumArrowRainChildren = 0x18;
    /// The number of arrow link slots of one arrow type.
    static constexpr s32 cNumArrowLinks = 4;

    /// Payload of the messages that drive the child device's state machine.
    /// This is the payload that uking::ai::SiteBossBowChildDeviceRoot expects.
    struct ChildDevicePayload {
        /* 0x00 */ ksys::act::Actor* mParentProc = nullptr;
        /* 0x08 */ ksys::act::BaseProcLink* mTargetLink = nullptr;
        /* 0x10 */ sead::Vector3f mTargetPos = sead::Vector3f::zero;
        /* 0x1c */ s32 mCount = 0;
        /// Bit 0: reflect among the children; bit 1: ignore the height offset.
        /* 0x20 */ u32 mFlags = 0;
    };
    KSYS_CHECK_SIZE_NX150(ChildDevicePayload, 0x28);

    /// Payload of the messages that move the sword after-images.
    /// This is the payload that uking::action::SiteBossSwordAfterImageMove expects.
    struct AfterImagePayload {
        /// The actor the after-image is spawned for.
        /* 0x00 */ ksys::act::Actor* mOwnerActor = nullptr;
        /* 0x08 */ sead::Vector3f mPos;
        /* 0x14 */ f32 mFrame = 0;
        /* 0x18 */ bool mIsFlagSet = false;
        /* 0x19 */ bool mIsShieldRepair = false;
        /* 0x1a */ bool mIsElecSword = false;
        /* 0x1b */ bool mIsElecShield = false;
    };
    KSYS_CHECK_SIZE_NX150(AfterImagePayload, 0x20);

    /// Sends @a type to the child device at @a target_index, or to every child device if
    /// @a target_index is cNumChildDevices or greater.
    /// The message carries a ChildDevicePayload; if @a rail is not null, the target position is
    /// the average position of the rail's points offset by the boss's position.
    /// The body (0x710066c164) has not been decompiled yet; only its signature is known.
    void sendMessageToChildDevices(ksys::act::Actor* actor, ksys::act::BaseProcLink* target_link,
                                   ksys::MessageType type, s32 target_index, u32 flags,
                                   ksys::map::Rail* rail);

    /// Sends the 0x800005C message with @a value to the boss's child device actors.
    void sendMsg800005C(int value);

    /// Sends the 0x800004F message with @a link as the payload to @a count of the boss's child
    /// device actors.
    /// The body (0x710066c540) has not been decompiled yet; only its signature is known.
    void sendMsg800004F(ksys::act::BaseProcLink* link, s32 count);

    /// Sends the message that was queued for the child device at @a index, if there is one.
    bool sendPendingChildMessage(s32 index);

    /// Registers @a actor as the child device at @a index if that slot is still empty.
    void setChildDevice(ksys::act::Actor* actor, s32 index);

    /// Registers @a actor as the normal arrow at @a index. If the slot already holds an arrow,
    /// that arrow is deleted and @a actor takes its place.
    void setNormalArrow(ksys::act::Actor* actor, s32 index);

    /// Registers @a actor as the piercing bullet. If the slot already holds a bullet, that bullet
    /// is deleted and @a actor takes its place.
    void setPierceBullet(ksys::act::Actor* actor);

    /// Registers @a actor as the reflected arrow at @a index. If the slot already holds an arrow,
    /// that arrow is deleted and @a actor takes its place.
    void setReflectArrow(ksys::act::Actor* actor, s32 index);

    /// Registers @a actor as the arrow rain child at @a index. If the slot already holds a child,
    /// that child is deleted and @a actor takes its place.
    void setArrowRainChild(ksys::act::Actor* actor, s32 index);

    /// Returns the link to the normal arrow at @a index.
    ksys::act::BaseProcLink* getNormalArrowLink(s32 index);

    /// Returns the link to the piercing bullet.
    ksys::act::BaseProcLink* getPierceBulletLink();

    /// Returns the link to the reflected arrow at @a index.
    ksys::act::BaseProcLink* getReflectArrowLink(s32 index);

    /// Returns the link to the arrow rain child at @a index.
    ksys::act::BaseProcLink* getArrowRainChildLink(s32 index);

    /// Returns the link to a random spawned child device other than @a index.
    ksys::act::BaseProcLink* getRandomOtherChildLink(s32 index);

    /// Returns the index of the next spawned child device in the direction @a step, starting from
    /// @a start and skipping @a skip.
    s32 findNextLiveChildDeviceIdx(s32 start, s32 step, s32 skip);

    /// Places the child device at @a index at @a mtx with unit scale and gives it @a speed
    /// towards @a pos, or moves the already spawned child device there.
    void setChildDeviceTransformAndVelocity(const sead::Vector3f* pos, s32 index, f32 speed,
                                            f32 scale);

    /// Places the child device at @a index that is ready to spawn at @a mtx, wakes it up and
    /// links it to the boss. @a payload is queued for the after-image message if @a owner is
    /// not null.
    void setupChildDeviceAtMtx(ksys::act::Actor* owner, const sead::Matrix34f* mtx, s32 index,
                               const AfterImagePayload& payload);

    /// Updates the child device at @a index: spawns it if it is ready, or places/wakes it if it
    /// has already been spawned.
    void updateChildDeviceCreation(s32 index);

    /// Spawns the child devices automatically and sends the queued after-image messages.
    void calcChildDeviceSpawn(f32 delta);

    /// Puts the child device actor at @a index to sleep.
    void sleepChildDevice(s32 index);

    /// Requests the deletion of the child device actor at @a index.
    void deleteLaterChildDevice(s32 index);

    /// Puts every live child device actor to sleep.
    void sleepChildLinks();

    /// Requests the deletion of every live child device actor.
    /// The body (0x710066bc04) has not been decompiled yet; only its signature is known.
    void deleteLaterChildLinks();

    /// Deletes the child device actor handles and requests the deletion of the child device
    /// actors.
    void deleteChildDevices();

    /// Sets the number of child devices that are spawned automatically to @a count and requests
    /// the deletion of every live child device actor.
    void deleteLaterAllChildDevices(s32 count);

    /// The boss that owns the child devices.
    /* 0x00 */ ksys::act::Actor* mOwner = nullptr;
    /// Whether the child devices are spawned automatically.
    /* 0x08 */ bool mAutoCreateChildDevices = false;
    /// Time in seconds between two automatic child device spawns.
    /* 0x0c */ f32 mChildDeviceSpawnInterval = 0;
    /// Time left until the next automatic child device spawn.
    /* 0x10 */ f32 mChildDeviceSpawnTimer = 0;
    /// Name of the actor that is spawned as a child device.
    /* 0x18 */ sead::FixedSafeString<64> mChildDeviceActorName;

    /// The parameters passed to the child device actors when they are spawned.
    /* 0x70 */ s32 mAttackPower = 0;
    /* 0x74 */ f32 mScaleTime = 0;
    /* 0x78 */ f32 mRange = 0;
    /* 0x7c */ f32 mScale = 0;
    /* 0x80 */ f32 mAtkRadiusMax = 0;
    /* 0x84 */ s32 mAtMinDamage = 0;
    /* 0x88 */ sead::Vector3f mPosOffset;

    /// The number of child devices that are spawned automatically.
    /* 0x94 */ s32 mChildDeviceCount = 0;
    /// Whether the child devices are updated in calcChildDeviceSpawn().
    /* 0x98 */ bool mChildDeviceUpdateEnabled = false;
    /// Whether the messages sent to the child devices tell them to ignore the target's height
    /// offset.
    /* 0x99 */ bool mIsIgnoreHeightOffset = false;
    /// Bit mask of the child devices that have been spawned.
    /* 0x9c */ u32 mChildDeviceCreatedMask = 0;

    /// Handles of the child device actors.
    /* 0xa0 */ sead::SafeArray<ksys::act::BaseProcHandle, cNumChildDevices> mChildDeviceHandles;
    /// Links to the child device actors that have been spawned.
    /* 0x1e0 */ sead::SafeArray<ksys::act::BaseProcLink, cNumChildDevices> mChildDeviceLinks;
    /// Links to the normal arrow actors that the bow boss has shot.
    /* 0x320 */ sead::SafeArray<ksys::act::BaseProcLink, cNumArrowLinks> mNormalArrowLinks;
    /// Link to the piercing bullet actor that the bow boss has shot.
    /* 0x360 */ ksys::act::BaseProcLink mPierceBulletLink;
    /// Links to the arrows that were reflected by the shield boss.
    /* 0x370 */ sead::SafeArray<ksys::act::BaseProcLink, cNumArrowLinks> mReflectArrowLinks;
    /// Links to the arrow rain child actors.
    /* 0x3b0 */ sead::SafeArray<ksys::act::BaseProcLink, cNumArrowRainChildren>
        mArrowRainChildLinks;

    /// The transceiver IDs of the child device actors.
    /* 0x530 */ sead::SafeArray<ksys::MesTransceiverId, cNumChildDevices>
        mChildDeviceTransceiverIds;
    /// Payloads of the child device messages, reused for every child and every arrow rain child.
    /* 0x710 */ sead::SafeArray<ChildDevicePayload, cNumArrowRainChildren> mMessagePayloads;
    /// Payloads of the sword after-image messages, one per child device.
    /* 0xad0 */ sead::SafeArray<AfterImagePayload, cNumChildDevices> mAfterImagePayloads;
    /// The child device messages that could not be sent yet.
    /* 0xd50 */ sead::SafeArray<ksys::MessageType, cNumArrowRainChildren> mPendingMessages;
    /// Protects the message payloads and the pending messages.
    /* 0xdb0 */ uking::act::SpinLock mMessageLock;
};
KSYS_CHECK_SIZE_NX150(SiteBossChildActors, 0xdb8);

}  // namespace uking
