#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class Attenuator;

/// Spatial calculator attached to a sound source. Only the members and methods used by
/// decompiled code are modelled.
class SpatialCalculator {
    SEAD_RTTI_BASE(SpatialCalculator)
public:
    /// Parameters needed to set up a spatial calculator.
    class Setting {
    public:
        void initialize();

        /// Whether the owning sound source is unified with another one.
        bool isUnified() const { return (mFlags & 0x2) != 0; }

        /// Whether listener directivity attenuation is applied to the sound source.
        bool isListenerDirectivityEnabled() const { return (mFlags >> 5) & 1; }

    private:
        friend class SoundSourceUnifierTarget;

        u8 _00[0x10];
        Attenuator* mAttenuator;  // 0x10
        u8 _18[0x10];
        u16 mFlags;            // 0x28
        u16 mAreaActiveFlags;  // 0x2a
        u8 _2c[0xc];
    };
    static_assert(sizeof(Setting) == 0x38, "aal::SpatialCalculator::Setting size mismatch");

    virtual ~SpatialCalculator() = default;

    virtual void setup(const Setting& setting);
    virtual void calc(bool);
    virtual void reset();

    void initialize(s32 index, u32* dirtyCounter, sead::Heap* heap);
    void finalize();
    void detachShape(bool);
    bool hasSetting(const Setting& setting) const;
    void beginReferred();
    void endReferred();
    bool isReferred() const;

private:
    friend class SpatialCalculatorPool;
    friend class SoundSourceUnifierTarget;

    u8 _08[0x18];      // 0x08
    Setting mSetting;  // 0x20
    u8 _58[0x10];      // 0x58
    s32 mIndex;        // 0x68
    u8 _6c[0x6c];      // 0x6c
};
KSYS_CHECK_SIZE_NX150(SpatialCalculator, 0xd8);

}  // namespace aal
