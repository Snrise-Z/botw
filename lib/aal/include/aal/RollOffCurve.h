#pragma once

#include <basis/seadTypes.h>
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
    u8 _90[0x68];                      // 0x90 (debug graph parameters)
};
KSYS_CHECK_SIZE_NX150(RollOffCurve, 0xf8);

}  // namespace aal
