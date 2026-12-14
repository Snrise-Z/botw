#include "aal/UnitDistanceCurve.h"

#include <heap/seadExpHeap.h>
#include <math/seadMathCalcCommon.h>

#include "Game/seadXmlDocument.h"
#include "aal/System.h"
#include "aal/UnitDistanceCurveReader.h"
#include "aal/UnitDistanceCurveXmlReader.h"
#include "aal/UnitDistanceCurveXmlWriter.h"

namespace aal {

namespace {

// Values at or below this magnitude are treated as the minimum non-zero distance.
const f32 cMinRatio = 3.0517578125e-05f;
// Smallest attenuation value the routines treat as non-zero.
const f32 cMinValue = 3.0518509447574615e-05f;
// Values between this bound and cMinValue are flushed to zero.
const f32 cNegMinValue = -3.0517578125e-05f;

// Flushes tiny values to zero to keep the curve from lingering at near-zero magnitudes.
f32 flushTinyToZero(f32 value) {
    if (value > cNegMinValue && value < cMinValue)
        value = 0.0f;
    return value;
}

}  // namespace

// NON_MATCHING: the compiler evaluates the default (Log) curve's maximum distance at run time
// instead of folding the Linear case to a constant, and schedules the initial member stores
// differently; the computed values are identical.
UnitDistanceCurve::UnitDistanceCurve(const sead::SafeString& name)
    : mCurveType(CurveType::Log), mStartValue(1.0f), mEndValue(0.0f), mHoldDistance(0.0f),
      mUnitDistance(1.0f), mDecayRatio(0.5f), mCullingStartDistance(0.0f), mDrawGraph(false),
      mUseOwnGraphParam(false), mGraphRange(200.0f), mGraphPosX(300.0f), mGraphPosY(100.0f),
      mGraphWidth(800.0f), mGraphHeight(400.0f), mGraphGridX(10.0f), mGraphGridY(0.1f),
      mGraphSampleCount(128), mGraphMarkerRadius(5.0f), mGraphTextColor(1.0f, 1.0f, 1.0f, 1.0f),
      mGraphBackgroundColor(0.1f, 0.1f, 0.1f, 0.5f), mGraphMarkerDistance(0.0f),
      mGraphCullingDistance(0.0f), mGraphCullingMargin(0.0f), mGraphDrawBackground(true),
      mGraphDrawCurve(true), mGraphDrawText(true), mGraphTextScale(0.1f), mAttenuatorId(0),
      mShowAttenuator(false) {
    setObjName(name);
    updateMaxDistance_();
}

UnitDistanceCurve::~UnitDistanceCurve() {}

// NON_MATCHING: the operands of the commutative multiplication of the linear interpolation are
// emitted in the opposite order; the result is identical.
f32 UnitDistanceCurve::interpolate(f32 param) const {
    if (param <= mHoldDistance)
        return mStartValue;

    if (param > mMaxDistance)
        return 0.0f;

    if (mDecayRatio == 1.0f)
        return mStartValue;

    if (mDecayRatio == 0.0f)
        return mEndValue;

    const f32 distance = param - mHoldDistance;
    f32 ratio = 0.0f;
    if (mCurveType == CurveType::Log) {
        ratio = sead::Mathf::pow(mDecayRatio, distance / mUnitDistance);
    } else if (mCurveType == CurveType::Linear) {
        ratio = 1.0f - (1.0f - mDecayRatio) * (distance / mUnitDistance);
        ratio = sead::Mathf::clampMin(ratio, 0.0f);
    }

    const f32 value = mEndValue + ratio * (mStartValue - mEndValue);
    return flushTinyToZero(value);
}

void UnitDistanceCurve::updateMaxDistance_() {
    mMaxDistance = sead::Mathf::maxNumber();

    if (mStartValue < mEndValue)
        return;

    if (mStartValue <= 0.0f) {
        mMaxDistance = 0.0f;
        return;
    }

    if (mEndValue > 0.0f)
        return;

    if (mDecayRatio == 0.0f) {
        mMaxDistance = mHoldDistance;
        return;
    }

    f32 ratio = (0.0f - mEndValue) / (mStartValue - mEndValue);
    ratio = sead::Mathf::clampMin(ratio, cMinRatio);

    f32 distance = 0.0f;
    if (mCurveType == CurveType::Log)
        distance = sead::Mathf::logTable(ratio) / sead::Mathf::logTable(mDecayRatio);
    else if (mCurveType == CurveType::Linear)
        distance = (1.0f - ratio) / (1.0f - mDecayRatio);

    mMaxDistance = distance * mUnitDistance + mHoldDistance;
}

// NON_MATCHING: when updateMaxDistance_ is inlined the compiler assigns different registers and
// orders the operands of the commutative multiplications and additions differently; the values are
// identical.
void UnitDistanceCurve::setupFromResourceReader(const UnitDistanceCurveReader& reader,
                                                sead::Heap* heap) {
    if (!reader.isValid())
        return;

    mCurveType = reader.getCurveType();
    updateMaxDistance_();

    const f32 start = reader.getStartValue();
    if (start >= 0.0f && start <= 1.0f) {
        mStartValue = start;
        updateMaxDistance_();
    }

    const f32 end = reader.getEndValue();
    if (end >= 0.0f && end <= 1.0f) {
        mEndValue = end;
        updateMaxDistance_();
    }

    const f32 hold = reader.getHoldDistance();
    if (hold >= 0.0f) {
        mHoldDistance = hold;
        updateMaxDistance_();
    }

    const f32 unit = reader.getUnitDistance();
    if (unit > 0.0f) {
        mUnitDistance = unit;
        updateMaxDistance_();
    }

    const f32 decay = reader.getDecayRatio();
    if (decay >= 0.0f && decay <= 1.0f) {
        mDecayRatio = decay;
        updateMaxDistance_();
    }

    const f32 culling = reader.getCullingStartDistance();
    if (culling >= 0.0f)
        mCullingStartDistance = culling;
}

void UnitDistanceCurve::saveToXmlDocument(bool flag) {
    sead::Heap* heap =
        sead::ExpHeap::create(0, "unit_distance_curve_xml", System::instance()->getHeap(), 8,
                              sead::Heap::cHeapDirection_Forward, false);
    sead::XmlDocument* document = sead::XmlDocument::create(nullptr, heap, false, 0x4000);

    UnitDistanceCurveXmlWriter writer(document);
    writer.write(*this, heap);
    writer.saveToHostFile(getObjName(), heap, flag);

    heap->destroy();
}

// NON_MATCHING: when updateMaxDistance_ is inlined the compiler assigns different registers and
// orders the operands of the commutative multiplications and additions differently; the values are
// identical.
void UnitDistanceCurve::loadFromXmlDocument(const sead::SafeString& path) {
    sead::Heap* heap =
        sead::ExpHeap::create(0x100000, "unit_distance_curve_reader", System::instance()->getHeap(),
                              8, sead::Heap::cHeapDirection_Reverse, false);

    {
        UnitDistanceCurveXmlReader reader(getObjName(), path, heap);
        if (reader.isLoaded()) {
            mCurveType = reader.getCurveType();
            updateMaxDistance_();

            const f32 start = reader.getStartValue();
            if (start >= 0.0f && start <= 1.0f) {
                mStartValue = start;
                updateMaxDistance_();
            }

            const f32 end = reader.getEndValue();
            if (end >= 0.0f && end <= 1.0f) {
                mEndValue = end;
                updateMaxDistance_();
            }

            const f32 hold = reader.getHoldDistance();
            if (hold >= 0.0f) {
                mHoldDistance = hold;
                updateMaxDistance_();
            }

            const f32 unit = reader.getUnitDistance();
            if (unit > 0.0f) {
                mUnitDistance = unit;
                updateMaxDistance_();
            }

            const f32 decay = reader.getDecayRatio();
            if (decay >= 0.0f && decay <= 1.0f) {
                mDecayRatio = decay;
                updateMaxDistance_();
            }

            const f32 culling = reader.getCullingStartDistance();
            if (culling >= 0.0f)
                mCullingStartDistance = culling;
        }
    }

    heap->destroy();
}

}  // namespace aal
