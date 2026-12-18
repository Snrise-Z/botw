#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Camera;
}

namespace agl {
class DrawContext;
}

namespace gsys {

class ModelSceneContext;

/// The visualisation and debug draw data of a ModelScene.
class ModelSceneDebug : public sead::hostio::Node {
public:
    /// The debug flags stored in mFlags.
    enum Flag {
        /// Overrides bit 0 of the GPU visualize mask.
        Flag_VisualizeMaskBit0 = 1 << 2,
        /// Uses the debug clear colour instead of the layer's clear colour.
        Flag_DebugClearColor = 1 << 3,
        /// Zeroes the polygon offset of the opaque render state.
        Flag_DisableOpaPolygonOffset = 1 << 4,
        /// Zeroes the polygon offset of the translucent render state.
        Flag_DisableXluPolygonOffset = 1 << 5,
        /// Zeroes the polygon offset of the reversed render state.
        Flag_DisableRevPolygonOffset = 1 << 6,
    };

    /// The three values that bound the range the GPU visualize shader works on.
    struct VisualizeRange {
        s32 mMin;     // 0x00
        s32 mCenter;  // 0x04
        s32 mMax;     // 0x08
    };
    KSYS_CHECK_SIZE_NX150(VisualizeRange, 0x0c);

    void calcGPU(ModelSceneContext* context, const sead::Camera* camera);
    void calcDebug(ModelSceneContext* context);
    void drawVisualizeOpa(agl::DrawContext* draw_context, ModelSceneContext* context) const;
    void drawVisualizeXlu(agl::DrawContext* draw_context, ModelSceneContext* context) const;
    bool isDebugClearColor() const;

    /// Non-zero while a debug visualisation is enabled.
    u64 getVisualizeMask() const { return mVisualizeMask; }

private:
    friend class ModelScene;

    u8 _08[0x10 - 0x08];  // 0x08
    u16 mFlags;           // 0x10: Flag
    u8 _12;               // 0x12
    /// The visualize type the mask of visualize types is built from: the single selected type in
    /// mVisualizeRangeType mode 0, the lower bound in mode 1 and the upper bound in mode 2.
    u8 mVisualizeType;  // 0x13
    /// How mVisualizeType is turned into the mask of visualize types: 0 selects a single type,
    /// 1 the types from mVisualizeType upwards, 2 the types up to mVisualizeType and 3 all of them.
    u8 mVisualizeRangeType;  // 0x14
    /// The view whose layer the debug GPU pass is calculated for.
    u8 mDebugViewIndex;   // 0x15
    u8 _16[0x18 - 0x16];  // 0x16
    /// A value handed to the GPU visualize shader as is.
    u32 mVisualizeValue;  // 0x18
    u32 _1c;              // 0x1c
    /// Selects the shader variation (through calcDebug) and whether the debug clear colour is used.
    u32 mDebugMode;                  // 0x20
    sead::Color4f mDebugClearColor;  // 0x24
    sead::Color4f mForceBlendColor;  // 0x34
    u32 _44;                         // 0x44
    u64 mVisualizeMask;              // 0x48
    u8 _50[0x78 - 0x50];             // 0x50
    /// The visualize range selected while bit 19 of mVisualizeMask is set.
    VisualizeRange mVisualizeRange19;  // 0x78
    /// The visualize range selected while bit 21 of mVisualizeMask is set.
    VisualizeRange mVisualizeRange21;  // 0x84
    /// The visualize range selected while bit 20 of mVisualizeMask is set.
    VisualizeRange mVisualizeRange20;  // 0x90
    /// The visualize range selected while bit 22 of mVisualizeMask is set.
    VisualizeRange mVisualizeRange22;  // 0x9c
};

}  // namespace gsys
