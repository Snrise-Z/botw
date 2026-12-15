#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Base class for input devices that produce pad input from callbacks.
class PadInputDevice {
    SEAD_RTTI_BASE(PadInputDevice)
public:
    /// The state of the pointer that is reported by the pointer callback.
    struct PointerState {
        bool mIsOn;          // 0x00
        bool mTouchKeyHold;  // 0x01
        u8 _2[2];
        sead::Vector2f mPos;  // 0x04
    };

    /// The stick values that are reported by the stick callback.
    struct StickValues {
        sead::Vector2f mSticks[2];  // 0x00, 0x08
    };

    PadInputDevice();
    virtual ~PadInputDevice();

    virtual void sampleInputsFromCallbacks();

    void initBitInputCallbackEntriesMaybe();
    bool isPointerCallbackBound() const;
    bool isStickCallbackBound() const;
    u32 getHoldMask() const;
    const StickValues& getStickValues() const;
    const PointerState* getPointerState() const;

private:
    /* 0x008 */ u32 mHoldMask{};
    /* 0x00c */ u8 _0c[4];
    // Bit input callback entries.
    /* 0x010 */ u8 _10[0x400];
    /* 0x410 */ StickValues mStickValues;
    // Stick callback.
    /* 0x420 */ u8 _420[0x20];
    /* 0x440 */ PointerState mPointerState;
    /* 0x44c */ u8 _44c[4];
    // Pointer callback.
    /* 0x450 */ u8 _450[0x20];
    /* 0x470 */ u8 _470[0x10];
};
KSYS_CHECK_SIZE_NX150(PadInputDevice, 0x480);

/// Sets up the pad bit input callbacks of \a device and binds them to the mask controller.
void constructPadBitInputCallbacks(PadInputDevice* device);

}  // namespace uking
