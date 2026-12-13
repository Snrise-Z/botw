#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Base class for input devices that produce pad input from callbacks.
class PadInputDevice {
    SEAD_RTTI_BASE(PadInputDevice)
public:
    PadInputDevice();
    virtual ~PadInputDevice();

    virtual void sampleInputsFromCallbacks();

    void initBitInputCallbackEntriesMaybe();
    bool isPointerCallbackBound();
    bool isStickCallbackBound();
    u32 getHoldMask() const;
    const sead::Vector2f& getStickValues() const;

private:
    /* 0x008 */ u32 mHoldMask{};
    /* 0x00c */ u8 _0c[4];
    // Bit input callback entries.
    /* 0x010 */ u8 _10[0x400];
    /* 0x410 */ sead::Vector2f mStickValues;
    /* 0x418 */ u8 _418[8];
    // Stick callback.
    /* 0x420 */ u8 _420[0x20];
    /* 0x440 */ u16 mPointerState{};
    /* 0x442 */ u8 _442[0xe];
    // Pointer callback.
    /* 0x450 */ u8 _450[0x20];
    /* 0x470 */ u8 _470[0x10];
};
KSYS_CHECK_SIZE_NX150(PadInputDevice, 0x480);

}  // namespace uking
