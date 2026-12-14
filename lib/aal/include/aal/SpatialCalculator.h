#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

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

    private:
        u8 _00[0x28];
        u8 mFlags;  // 0x28
        u8 _29[0xf];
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

    u8 _08[0x60];  // 0x08
    s32 mIndex;    // 0x68
    u8 _6c[0x6c];  // 0x6c
};
KSYS_CHECK_SIZE_NX150(SpatialCalculator, 0xd8);

}  // namespace aal
