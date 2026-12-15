#pragma once

#include <container/seadOffsetList.h>
#include <gfx/seadColor.h>

#include "KingSystem/Utils/Types.h"
#include "aal/Curve.h"
#include "aal/CustomCurveSegment.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class CustomCurveReader;
class CustomCurveXmlWriter;

/// Curve made up of explicitly authored control points loaded from a resource or XML document.
class CustomCurve : public Curve {
    SEAD_RTTI_OVERRIDE(CustomCurve, Curve)
public:
    explicit CustomCurve(const sead::SafeString& name);
    ~CustomCurve() override;

    f32 interpolate(f32 param) const override;

    void drawGraph(sead::DrawContext* context, sead::TextWriter* writer,
                   const DrawGraphArg* arg) const override;
    void draw3DGraph(sead::DrawContext* context, const sead::Camera& camera,
                     const sead::Projection& projection, const sead::Viewport& viewport,
                     const Curve3DDrawArg* arg) const override;

    void saveToXmlDocument(bool flag) override;
    void loadFromXmlDocument(const sead::SafeString& path) override;

    void setupFromResourceReader(const CustomCurveReader& reader, sead::Heap* heap);
    bool addSegment(CustomCurveSegment* segment);

private:
    friend class CustomCurveXmlWriter;

    sead::OffsetList<CustomCurveSegment> mSegments;  // 0x68

    f32 mMinValue;             // 0x80
    f32 mMaxValue;             // 0x84
    sead::Color4f mLineColor;  // 0x88

    bool mDrawGraph;         // 0x98
    bool mUseOwnGraphParam;  // 0x99
    u8 _9a[2];               // 0x9a

    /// Layout of the debug graph. Used by drawGraph when no argument is supplied; the values are
    /// taken from the global attenuation manager unless mUseOwnGraphParam is set.
    f32 mGraphRange;                      // 0x9c
    f32 mGraphPosX;                       // 0xa0
    f32 mGraphPosY;                       // 0xa4
    f32 mGraphWidth;                      // 0xa8
    f32 mGraphHeight;                     // 0xac
    f32 mGraphGridX;                      // 0xb0
    f32 mGraphGridY;                      // 0xb4
    s32 mGraphSampleCount;                // 0xb8
    f32 mGraphMarkerRadius;               // 0xbc
    sead::Color4f mGraphTextColor;        // 0xc0
    sead::Color4f mGraphBackgroundColor;  // 0xd0
    f32 mGraphMarkerDistance;             // 0xe0
    f32 mGraphCullingDistance;            // 0xe4
    f32 mGraphCullingMargin;              // 0xe8
    bool mGraphDrawBackground;            // 0xec
    bool mGraphDrawCurve;                 // 0xed
    bool mGraphDrawText;                  // 0xee
    u8 _ef;                               // 0xef
    s32 mAttenuatorId;                    // 0xf0
    bool mShowAttenuator;                 // 0xf4
    u8 _f5[3];                            // 0xf5
};
KSYS_CHECK_SIZE_NX150(CustomCurve, 0xf8);

}  // namespace aal
