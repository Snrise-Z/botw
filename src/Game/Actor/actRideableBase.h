#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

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

        // 0x00
        ksys::as::ASList* mASList;
        // 0x08
        u8 _8;
        // 0x09
        bool mGearSlotIsSet;
        // 0x0a
        u8 _a[0x24];
        // 0x2e
        s8 mGearSlot;
    };

    /// Returns the gear slot to use for the current animation.
    s32 getGearSlotMaybe() {
        if (mASController.mGearSlotIsSet)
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
    u32 mFlags;
    // 0x10
    void* _10;
    // 0x18
    ASController mASController;

    // 0x48: fields that have not been decompiled yet.
    u8 _48[0x188 - 0x48];
    // 0x188: the current ride state (low byte) and ride state flags (upper bytes).
    u32 mRideState;
};

}  // namespace uking::act
