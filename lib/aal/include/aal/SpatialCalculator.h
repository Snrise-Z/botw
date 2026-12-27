#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

#include "aal/DebuggerResult.h"
#include "aal/SpatialCalcResult.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class Attenuator;
class Cone;
class Listener;
class Shape;
class SoundSourceUnifierSource;
class SpatialSetting;

/// Shared by sound sources with the same positioning and attenuation settings.
class SpatialCalculator {
    SEAD_RTTI_BASE(SpatialCalculator)
public:
    SpatialCalculator();

    /// Parameters needed to set up a spatial calculator.
    class Setting {
    public:
        Setting() : mFlags(0), mAreaActiveFlags(0) { initialize(); }
        void initialize();
        u64 getUserParam() const { return mUserParam; }

        bool isPanningEnabled() const { return (mFlags & 0x1) != 0; }
        bool isUnified() const { return (mFlags & 0x2) != 0; }
        bool useSoundSourceSizeForAttenuation() const { return (mFlags & 0x4) != 0; }
        bool useSoundSourceSizeForPanning() const { return (mFlags & 0x8) != 0; }
        bool isRotatingStereoEnabled() const { return (mFlags & 0x10) != 0; }
        bool isListenerDirectivityEnabled() const { return (mFlags >> 5) & 1; }

    private:
        friend class SoundSource;
        friend class SoundSourceUnifierSource;
        friend class SoundSourceUnifierTarget;
        friend class SpatialCalculator;
        friend class SpatialSetting;

        const sead::Matrix34f* mMatrix;   // 0x00
        const sead::Vector3f* mVelocity;  // 0x08
        Attenuator* mAttenuator;          // 0x10
        f32 mDopplerFactor;               // 0x18
        f32 mSoundSourceSize;             // 0x1c
        Shape* mShape;                    // 0x20
        u16 mFlags;                       // 0x28
        u16 mAreaActiveFlags;             // 0x2a
        u64 mUserParam;                   // 0x30
    };
    static_assert(sizeof(Setting) == 0x38, "aal::SpatialCalculator::Setting size mismatch");

    virtual ~SpatialCalculator();

    virtual void setup(const Setting& setting);
    /// Returns true if the sound source should be virtualized.
    virtual bool calc(bool stereo);
    virtual void reset();

    SpatialCalcResult* getResult(s32 index) const;
    s32 getResultNum() const;

    void initialize(s32 index, u32* dirtyCounter, sead::Heap* heap);
    void finalize();
    void detachPositioningInfo();
    bool detachShape(bool detachPositioning);
    bool hasSetting(const Setting& setting) const;
    void beginReferred();
    void endReferred();
    bool isReferred() const;

protected:
    virtual bool calcDistReduction_(SpatialCalcResult* result, const Listener& listener,
                                    s32 listenerIndex, DebuggerResult* debuggerResult);
    virtual void calcAngle_(SpatialCalcResult* result, const Listener& listener, bool stereo);
    virtual void calcDoppler_(SpatialCalcResult* result, const Listener& listener);

private:
    friend class Shape;
    friend class SoundSource;
    friend class SpatialCalculatorPool;
    friend class SoundSourceUnifierSource;
    friend class SoundSourceUnifierTarget;

    bool calcByListener_(SpatialCalcResult* result, const Listener& listener, s32 listenerIndex,
                         bool stereo, DebuggerResult* debuggerResult);
    void calcListenerDistanceAndDirectivity_(SpatialCalcResult* result, const Listener& listener);
    void calcAngleWithSoundSourceSize_(SpatialCalcResult* result, const Listener& listener,
                                       bool stereo);
    static void calcPan_(SpatialCalcResult* result, const Listener& listener,
                         const sead::Vector3f& position, s32 side);

    static f32 sMinVolume;
    sead::ListNode mShapeListNode;                          // 0x08
    bool mInitialized = false;                              // 0x18
    Setting mSetting;                                       // 0x20
    Cone* mCone = nullptr;                                  // 0x58
    bool mVirtualized = false;                              // 0x60
    s32 mReferenceCount = 0;                                // 0x64
    s32 mIndex = 0;                                         // 0x68
    u32* mDirtyCounter = nullptr;                           // 0x70
    u32 mLastDirtyCounter = 0;                              // 0x78
    mutable sead::Buffer<SpatialCalcResult> mResults;       // 0x80
    sead::CriticalSection mCriticalSection;                 // 0x90
    DebuggerResult mDebuggerResult = DebuggerResult::None;  // 0xd0
};
KSYS_CHECK_SIZE_NX150(SpatialCalculator, 0xd8);

}  // namespace aal
