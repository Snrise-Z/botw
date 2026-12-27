#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/Curve.h"
#include "aal/RollOffModel.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class IRollOffCurveStrategy;
class RollOffCurveReader;

/// Distance attenuation curve whose falloff follows a roll-off model.
class RollOffCurve : public Curve {
    SEAD_RTTI_OVERRIDE(RollOffCurve, Curve)
public:
    explicit RollOffCurve(const sead::SafeString& name);
    ~RollOffCurve() override;

    f32 interpolate(f32 param) const override;
    f32 getCullingStartDistance() const override;

    void drawGraph(sead::DrawContext* context, sead::TextWriter* writer,
                   const DrawGraphArg* arg) const override;
    void draw3DGraph(sead::DrawContext* context, const sead::Camera& camera,
                     const sead::Projection& projection, const sead::Viewport& viewport,
                     const Curve3DDrawArg* arg) const override;

    void saveToXmlDocument(bool flag) override;
    void loadFromXmlDocument(const sead::SafeString& path) override;

    void setupFromResourceReader(const RollOffCurveReader& reader, sead::Heap* heap);
    void createAndSetStrategy(RollOffModel model, sead::Heap* heap);

    void setRefDistance(f32 distance);
    void setMaxDistance(f32 distance);
    void setRollOffFactor(f32 factor);

    const RollOffModel& getRollOffModel() const { return mRollOffModel; }
    f32 getRefDistance() const { return mRefDistance; }
    f32 getMaxDistance() const { return mMaxDistance; }
    f32 getRollOffFactor() const { return mRollOffFactor; }
    f32 getStartValue() const { return mStartValue; }
    bool isIncreaseMode() const { return mIncreaseMode; }

private:
    void setStartValue_(f32 value) {
        if (value >= 0.0f && value <= 1.0f)
            mStartValue = value;
    }
    void setCullingStartDistance_(f32 distance) {
        if (distance >= 0.0f)
            mCullingStartDistance = distance;
    }

    IRollOffCurveStrategy* mStrategy;  // 0x68
    f32 mRefDistance;                  // 0x70
    f32 mMaxDistance;                  // 0x74
    f32 mRollOffFactor;                // 0x78
    f32 mStartValue;                   // 0x7c
    bool mIncreaseMode;                // 0x80
    u8 _81[3];                         // 0x81
    f32 mCullingStartDistance;         // 0x84
    f32 mPreCalcFactor;                // 0x88
    RollOffModel mRollOffModel;        // 0x8c

    bool mDrawGraph;         // 0x90
    bool mUseOwnGraphParam;  // 0x91
    u8 _92[2];               // 0x92

    /// Layout of the debug graph. Used by drawGraph when no argument is supplied; the values are
    /// taken from the global attenuation manager unless mUseOwnGraphParam is set.
    f32 mGraphRange;                      // 0x94
    f32 mGraphPosX;                       // 0x98
    f32 mGraphPosY;                       // 0x9c
    f32 mGraphWidth;                      // 0xa0
    f32 mGraphHeight;                     // 0xa4
    f32 mGraphGridX;                      // 0xa8
    f32 mGraphGridY;                      // 0xac
    s32 mGraphSampleCount;                // 0xb0
    f32 mGraphMarkerRadius;               // 0xb4
    sead::Color4f mGraphTextColor;        // 0xb8
    sead::Color4f mGraphBackgroundColor;  // 0xc8
    f32 mGraphMarkerDistance;             // 0xd8
    f32 mGraphCullingDistance;            // 0xdc
    f32 mGraphCullingMargin;              // 0xe0
    bool mGraphDrawBackground;            // 0xe4
    bool mGraphDrawCurve;                 // 0xe5
    bool mGraphDrawText;                  // 0xe6
    f32 mGraphTextScale;                  // 0xe8
    s32 mAttenuatorId;                    // 0xec
    bool mShowAttenuator;                 // 0xf0
    u8 _f1[7];                            // 0xf1
};
KSYS_CHECK_SIZE_NX150(RollOffCurve, 0xf8);

}  // namespace aal
