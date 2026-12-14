#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObj.h>

namespace agl::fx {

/// Base class of the occluded effects (Ofx) managed by OccludedEffectMgr.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface the decompiled callers need.
class OfxBase : public agl::env::EnvObj {
public:
    void setEnable(bool enable);
    void loadPresetByIndex(int index, bool force);

    virtual s16 getTypeID() const = 0;

    /// Draws the debug representation of the effect.
    virtual void drawDebugOfx(agl::DrawContext* context, s32 index) const;

    /// Requests that the effect include itself in the next debug draw.
    void requestDebugDraw() { mDrawDebugFlags |= 0x80; }

protected:
    // The members of agl::env::EnvObj end at 0x10a; its tail padding is reused here.
    u8 _10a[0xcc8 - 0x10a];  // 0x10a
    u16 mDrawDebugFlags;     // 0xcc8
};

}  // namespace agl::fx
