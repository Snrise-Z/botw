#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}
namespace ksys::as {
class ASList;
}

namespace uking::act {

/// Controls the animation state machine (AS) of a rideable actor such as a horse.
class RideableBase {
    SEAD_RTTI_BASE(RideableBase)
public:
    class ASController {
    public:
        /// Returns the gear slot whose animation is currently playing, or 0 if none is.
        s32 getPlayingGearSlotMaybe();

        /// Requests the animation @a name on the controller's AS list.
        void requestAS(const sead::SafeString& name, bool flag);

        // 0x00
        ksys::as::ASList* mASList;
        // 0x08
        u8 _8;
        /// The gear the horse is currently in.
        // 0x09
        u8 mCurrentGear;
        // 0x0a
        u8 _a;
        /// The gear that has been requested but not applied yet.
        // 0x0b
        u8 mRequestedGear;
        // 0x0c
        u8 _c[0x2e - 0x0c];
        // 0x2e
        s8 mGearSlot;
    };

    /// Returns the gear slot to use for the current animation.
    s32 getGearSlotMaybe() {
        if (mASController.mCurrentGear != 0)
            return mASController.mGearSlot;
        return mASController.getPlayingGearSlotMaybe();
    }

    virtual ~RideableBase();

    virtual void init();
    virtual void resetOnEnterCalc();
    virtual void onActorInit();
    virtual void calc();
    virtual void updatePositionMaybe();
    virtual void updateAS();
    virtual void handleMessage(const ksys::Message& message);
    virtual void getMaxAllowedGear();
    virtual s32 getRunnableFramesAtGearTop();
    virtual void getJumpCheckers();
    virtual void m14();
    virtual void m15_null();
    virtual void setAirTimeThreshold();

    // 0x08
    sead::Atomic<u32> mFlags;
    // 0x10
    void* _10;
    // 0x18
    ASController mASController;

    // 0x48: fields that have not been decompiled yet.
    u8 _48[0x148 - 0x48];
    /// Direction the AI wants the rideable to move in. Written by roam AIs.
    // 0x148
    sead::Vector3f mMoveDir;
    u8 _158[0x180 - 0x158];
};
KSYS_CHECK_SIZE_NX150(RideableBase, 0x180);

/// AS name requested when a rideable is falling.
extern const sead::SafeString cASNameRideableFall;

}  // namespace uking::act
