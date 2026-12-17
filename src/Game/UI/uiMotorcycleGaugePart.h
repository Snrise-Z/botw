#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <math/seadVectorFwd.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The Master Cycle Zero energy gauge shown while the motorcycle is active.
class MotorcycleGaugePart {
public:
    virtual ~MotorcycleGaugePart();

    void init(eui::LayoutEx* layout);
    void createAnimators();

    void update();
    void updateEnergy();

    void startOpenOrClose(bool open);
    void syncEnergyAnim();

    /// Plays @a index's animation from its current frame at the given rate.
    void playAnimFromCurrent(s32 index, f32 rate);
    /// Resets the displayed energy value to the maximum.
    void resetDisplayedValue();
    /// Resets the two "holding" animators to the state shown without a held item.
    void resetHoldingAnim();
    /// Resets the two "cursor" animators to the state shown without a held item.
    void resetCursorAnim();
    /// Sets the two "holding" animators for the given displayed energy value.
    void setEnergyAnimFrames(f32 frame);
    /// @return whether the energy increased since the last frame.
    bool isEnergyIncreased() const { return mFlags & Flag_EnergyIncreased; }
    /// Sets the displayed energy value used by the meter animator.
    void setDisplayedValue(f32 value) { mDisplayedValue = value; }

    f32 getAnimFrame(s32 index) const;
    bool isAnimAtEnd(s32 index) const;
    bool isAnimAtStart(s32 index) const;
    void setAnimFrame(s32 index, f32 frame);
    void setPanePos(const sead::Vector2f& pos);
    void updateEnergyGauge();

protected:
    /// State flags cleared at the start of every energy update.
    enum Flag : u8 {
        Flag_EnergyWarning = 1 << 0,
        Flag_GasOffPlayed = 1 << 1,
        Flag_EnergyIncreased = 1 << 2,
    };

    /// The animation names and the buffer that indexes them.
    ///
    /// The leading region is filled by the original static initializer with animation defaults (f32
    /// values and FLT_MAX sentinels); no decompiled code reads it, so the values are not reproduced
    /// and it stays zero-initialised here.
    struct Names {
        u8 _0[0x148];                                   // 0x000
        sead::Buffer<sead::SafeString> mAnimNames;      // 0x148
        sead::SafeString mAnimNameIn;                   // 0x158
        sead::SafeString mAnimNameMeter;                // 0x168
        sead::SafeString mAnimNameGasOff;               // 0x178
        sead::SafeString mAnimNameLoop;                 // 0x188
        sead::SafeString mAnimNameRecoverStartHolding;  // 0x198
        sead::SafeString mAnimNameRecoverEndHolding;    // 0x1a8
        sead::SafeString mAnimNameRecoverStartCursor;   // 0x1b8
        sead::SafeString mAnimNameRecoverEndCursor;     // 0x1c8
        sead::SafeString mAnimNameDemoOut;              // 0x1d8
    };
    KSYS_CHECK_SIZE_NX150(Names, 0x1e8);

    KSYS_VISIBILITY_HIDDEN static Names sNames;

    eui::LayoutEx* mLayout = nullptr;                                  // 0x08
    sead::SafeArray<eui::Animator*, 9> mAnimators{};                   // 0x10
    f32 mDisplayedValue = 0;                                           // 0x58
    u8 mFlags = 0;                                                     // 0x5c
    sead::FixedSafeString<64> mName = sead::SafeString::cEmptyString;  // 0x60
};
KSYS_CHECK_SIZE_NX150(MotorcycleGaugePart, 0xb8);

}  // namespace uking::ui
