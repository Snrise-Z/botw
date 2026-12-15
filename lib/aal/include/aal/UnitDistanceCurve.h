#pragma once

#include <gfx/seadColor.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>

#include "aal/Curve.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class UnitDistanceCurveReader;

/// Attenuation curve that decays over the distance to the listener.
class UnitDistanceCurve : public Curve {
    SEAD_RTTI_OVERRIDE(UnitDistanceCurve, Curve)
public:
    /// The interpolation type used between the curve's values.
    // clang-format off
    // The enum text is stringized verbatim, so the separators must not have spaces.
    SEAD_ENUM(CurveType, Log,Linear)
    // clang-format on

    explicit UnitDistanceCurve(const sead::SafeString& name);
    ~UnitDistanceCurve() override;

    f32 interpolate(f32 param) const override;

    f32 getCullingStartDistance() const override;

    void drawGraph(sead::DrawContext* context, sead::TextWriter* writer,
                   const DrawGraphArg* arg) const override;
    void draw3DGraph(sead::DrawContext* context, const sead::Camera& camera,
                     const sead::Projection& projection, const sead::Viewport& viewport,
                     const Curve3DDrawArg* arg) const override;

    void setupFromResourceReader(const UnitDistanceCurveReader& reader, sead::Heap* heap);

    void saveToXmlDocument(bool flag) override;
    void loadFromXmlDocument(const sead::SafeString& path) override;

    const CurveType& getCurveType() const { return mCurveType; }
    f32 getStartValue() const { return mStartValue; }
    f32 getEndValue() const { return mEndValue; }
    f32 getHoldDistance() const { return mHoldDistance; }
    f32 getUnitDistance() const { return mUnitDistance; }
    f32 getDecayRatio() const { return mDecayRatio; }

private:
    /// Recomputes mMaxDistance, the distance at which the curve reaches zero.
    void updateMaxDistance_();

    CurveType mCurveType;       // 0x68
    f32 mStartValue;            // 0x6c
    f32 mEndValue;              // 0x70
    f32 mHoldDistance;          // 0x74
    f32 mUnitDistance;          // 0x78
    f32 mDecayRatio;            // 0x7c
    f32 mCullingStartDistance;  // 0x80
    f32 mMaxDistance;           // 0x84

    bool mDrawGraph;         // 0x88
    bool mUseOwnGraphParam;  // 0x89
    u8 _8a[2];               // 0x8a

    /// Layout of the debug graph. Used by drawGraph when no argument is supplied; the values are
    /// taken from the global attenuation manager unless mUseOwnGraphParam is set.
    f32 mGraphRange;                      // 0x8c
    f32 mGraphPosX;                       // 0x90
    f32 mGraphPosY;                       // 0x94
    f32 mGraphWidth;                      // 0x98
    f32 mGraphHeight;                     // 0x9c
    f32 mGraphGridX;                      // 0xa0
    f32 mGraphGridY;                      // 0xa4
    s32 mGraphSampleCount;                // 0xa8
    f32 mGraphMarkerRadius;               // 0xac
    sead::Color4f mGraphTextColor;        // 0xb0
    sead::Color4f mGraphBackgroundColor;  // 0xc0
    f32 mGraphMarkerDistance;             // 0xd0
    f32 mGraphCullingDistance;            // 0xd4
    f32 mGraphCullingMargin;              // 0xd8
    bool mGraphDrawBackground;            // 0xdc
    bool mGraphDrawCurve;                 // 0xdd
    bool mGraphDrawText;                  // 0xde
    f32 mGraphTextScale;                  // 0xe0
    s32 mAttenuatorId;                    // 0xe4
    bool mShowAttenuator;                 // 0xe8
    u8 _ec[4];                            // 0xec
};
static_assert(sizeof(UnitDistanceCurve) == 0xf0, "aal::UnitDistanceCurve size mismatch");

}  // namespace aal
