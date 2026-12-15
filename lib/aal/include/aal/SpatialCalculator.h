#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

#include "aal/DebuggerResult.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class Attenuator;
class Shape;
class SoundSourceUnifierSource;
class SpatialSetting;
struct SpatialCalcResult;

/// Spatial calculator attached to a sound source. Only the members and methods used by
/// decompiled code are modelled.
class SpatialCalculator {
    SEAD_RTTI_BASE(SpatialCalculator)
public:
    SpatialCalculator();

    /// Parameters needed to set up a spatial calculator.
    class Setting {
    public:
        void initialize();

        /// Whether the owning sound source is unified with another one.
        bool isUnified() const { return (mFlags & 0x2) != 0; }

        /// Whether listener directivity attenuation is applied to the sound source.
        bool isListenerDirectivityEnabled() const { return (mFlags >> 5) & 1; }

    private:
        friend class SoundSource;
        friend class SoundSourceUnifierSource;
        friend class SoundSourceUnifierTarget;
        friend class SpatialSetting;

        const sead::Matrix34f* mMatrix;   // 0x00
        const sead::Vector3f* mVelocity;  // 0x08
        Attenuator* mAttenuator;          // 0x10
        f32 mDopplerFactor;               // 0x18
        f32 mSoundSourceSize;             // 0x1c
        Shape* mShape;                    // 0x20
        u16 mFlags;                       // 0x28
        u16 mAreaActiveFlags;             // 0x2a
        u8 _2c[0x4];                      // 0x2c
        u64 mUserParam;                   // 0x30
    };
    static_assert(sizeof(Setting) == 0x38, "aal::SpatialCalculator::Setting size mismatch");

    virtual ~SpatialCalculator() = default;

    virtual void setup(const Setting& setting);
    virtual bool calc(bool);
    virtual void reset();

    SpatialCalcResult* getResult(s32 index) const;
    s32 getResultNum() const;

    void initialize(s32 index, u32* dirtyCounter, sead::Heap* heap);
    void finalize();
    void detachShape(bool);
    bool hasSetting(const Setting& setting) const;
    void beginReferred();
    void endReferred();
    bool isReferred() const;

private:
    friend class SoundSource;
    friend class SpatialCalculatorPool;
    friend class SoundSourceUnifierSource;
    friend class SoundSourceUnifierTarget;

    u8 _08[0x18];                            // 0x08
    Setting mSetting;                        // 0x20
    u8 _58[0x10];                            // 0x58
    s32 mIndex;                              // 0x68
    u8 _6c[0x24];                            // 0x6c
    sead::CriticalSection mCriticalSection;  // 0x90
    DebuggerResult mDebuggerResult;          // 0xd0
    u8 _d4[0x4];                             // 0xd4
};
KSYS_CHECK_SIZE_NX150(SpatialCalculator, 0xd8);

}  // namespace aal
