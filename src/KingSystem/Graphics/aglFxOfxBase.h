#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObj.h>

namespace agl {
class DrawContext;
}

namespace agl::fx {

/// Base class of the occluded effects (Ofx) managed by OccludedEffectMgr.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface the decompiled callers need. The virtual functions are
/// listed in the same order as the original so that virtual calls land on the right slots.
class OfxBase : public agl::env::EnvObj {
public:
    void setEnable(bool enable);
    void loadPresetByIndex(int index, bool force);

    /// Returns the EnvObj type id of the effect.
    virtual s16 getTypeID() const = 0;
    /// Draws the debug representation of the effect, consuming mDrawFlags bit 0x80.
    virtual void drawDebugOfx(agl::DrawContext* context, s32 index) const = 0;

private:
    // The effect's instance state (elements, preset data and renderer state) is not modelled yet;
    // it occupies everything between the EnvObj base and mDrawFlags.
    alignas(8) u8 mInstanceData[0xcc8 - 0x110];  // 0x110

public:
    /// State flags; bit 0x80 requests that drawDebugOfx run for the current frame.
    u16 mDrawFlags;  // 0xcc8
};

}  // namespace agl::fx
