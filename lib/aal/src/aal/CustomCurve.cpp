#include "aal/CustomCurve.h"

#include <cstddef>

#include <basis/seadNew.h>
#include <heap/seadExpHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "Game/seadXmlDocument.h"
#include "aal/CustomCurveReader.h"
#include "aal/CustomCurveXmlWriter.h"
#include "aal/System.h"

namespace aal {

namespace {

// Power used by the curve interpolation. The sead library in this repository implements
// sead::Mathf::pow with std::pow, but the original used the sead logarithm/exponential tables
// with explicit handling of a zero base, so the original computation is reproduced here.
f32 curvePow(f32 base, f32 exponent) {
    if (base == 0.0f) {
        if (exponent > 0.0f)
            return 0.0f;
        if (exponent < 0.0f)
            return sead::Mathf::infinity();
        return 1.0f;
    }

    return sead::Mathf::expTable(sead::Mathf::logTable(base) * exponent);
}

}  // namespace

// NON_MATCHING: the compiler schedules the member initializer stores in a different order and
// materializes the white text color from immediates instead of a constant pool entry; the
// initialized values are identical.
CustomCurve::CustomCurve(const sead::SafeString& name) : Curve(name) {
    mMinValue = 0.0f;
    mMaxValue = 0.0f;
    mLineColor = sead::Color4f(1.0f, 0.0f, 1.0f, 1.0f);
    mDrawGraph = false;
    mUseOwnGraphParam = false;
    mGraphRange = 200.0f;
    mGraphPosX = 300.0f;
    mGraphPosY = 100.0f;
    mGraphWidth = 800.0f;
    mGraphHeight = 400.0f;
    mGraphGridX = 10.0f;
    mGraphGridY = 0.1f;
    mGraphSampleCount = 128;
    mGraphMarkerRadius = 5.0f;
    mGraphTextColor = sead::Color4f(1.0f, 1.0f, 1.0f, 1.0f);
    mGraphBackgroundColor = sead::Color4f(0.1f, 0.1f, 0.1f, 0.5f);
    mGraphMarkerDistance = 0.0f;
    mGraphCullingDistance = 0.0f;
    mGraphCullingMargin = 0.0f;
    mGraphDrawBackground = true;
    mGraphDrawCurve = true;
    mGraphDrawText = true;
    mAttenuatorId = 0;
    mShowAttenuator = false;
    mSegments.initOffset(offsetof(CustomCurveSegment, mListNode));
}

// The original emits the deleting destructor as a call to this function; keeping the destructor
// out of line stops the compiler from duplicating its body into the deleting destructor.
// NON_MATCHING: the operands of the commutative pointer addition that converts a list node back
// to its object are emitted in the opposite order; the logic is otherwise identical.
__attribute__((noinline)) CustomCurve::~CustomCurve() {
    const auto end = mSegments.robustEnd();
    for (auto it = mSegments.robustBegin(); it != end;) {
        CustomCurveSegment* segment = &*it;
        mSegments.erase(segment);
        delete segment;
        ++it;
    }
}

void CustomCurve::setupFromResourceReader(const CustomCurveReader& reader, sead::Heap* heap) {
    if (!reader.isValid())
        return;

    for (s32 i = 0; i < reader.getNumOfSegments(); ++i) {
        CustomCurveSegment* segment = new (heap, 8) CustomCurveSegment;
        const CustomCurveSegment* param = reader.getSegmentParam(i);
        segment->mPos = param->mPos;
        segment->mValue = param->mValue;
        segment->mType = param->mType;
        segment->mCoef = param->mCoef;
        addSegment(segment);
    }
}

// NON_MATCHING: while reordering the list the compiler keeps object pointers instead of the
// original's node pointers and assigns different registers; the ordering logic is identical.
bool CustomCurve::addSegment(CustomCurveSegment* segment) {
    if (!segment)
        return false;

    for (const CustomCurveSegment& s : mSegments) {
        if (s.mPos == segment->mPos)
            return false;
    }

    mSegments.pushBack(segment);

    if (mSegments.size() >= 2) {
        for (CustomCurveSegment* s = mSegments.nth(1); s;) {
            CustomCurveSegment* next = mSegments.next(s);
            CustomCurveSegment* prev = mSegments.prev(s);
            if (prev && prev->mPos > s->mPos) {
                while (prev && prev->mPos > s->mPos)
                    prev = mSegments.prev(prev);
                mSegments.erase(s);
                if (prev)
                    mSegments.insertAfter(prev, s);
                else
                    mSegments.pushFront(s);
            }
            s = next;
        }
    }

    return true;
}

// NON_MATCHING: the compiler emits extra null checks for the list lookup and selects conditional
// moves in the power helper instead of branches; the interpolated value is identical.
f32 CustomCurve::interpolate(f32 param) const {
    if (param < 0.0f)
        return 0.0f;

    const CustomCurveSegment* current = mSegments.back();
    if (!current)
        return 0.0f;

    while (param < current->mPos) {
        current = mSegments.prev(current);
        if (!current)
            return 0.0f;
    }

    const CustomCurveSegment* next = mSegments.next(current);
    if (!next)
        return current->mValue;

    const f32 coef = current->mCoef;
    if (coef < 0.0f)
        return 0.0f;

    const f32 value = current->mValue;
    if (param == current->mPos)
        return value;

    const f32 nextPos = next->mPos;
    if (nextPos == current->mPos)
        return next->mValue;

    const f32 delta = next->mValue - value;
    const f32 ratio = (param - current->mPos) / (nextPos - current->mPos);

    switch (current->mType.value()) {
    case CustomCurveType::Linear:
        return value + delta * ratio;
    case CustomCurveType::Exp:
        return value + delta * curvePow(ratio, coef);
    case CustomCurveType::Log:
        return value + delta * curvePow(ratio, 1.0f / coef);
    case CustomCurveType::Sin: {
        f32 x = sead::Mathf::sin(ratio * sead::Mathf::piHalf());
        if (coef != 1.0f)
            x = curvePow(x, coef);
        return value + delta * x;
    }
    case CustomCurveType::Cos: {
        f32 x = sead::Mathf::cos(ratio * sead::Mathf::piHalf());
        if (coef > 1.0f)
            x = curvePow(x, coef);
        return value + delta * (1.0f - x);
    }
    case CustomCurveType::Const:
        return value;
    default:
        return 0.0f;
    }
}

void CustomCurve::saveToXmlDocument(bool flag) {
    sead::Heap* heap = sead::ExpHeap::create(0, "custom_curve_xml", System::instance()->getHeap(),
                                             8, sead::Heap::cHeapDirection_Forward, false);
    sead::XmlDocument* document = sead::XmlDocument::create(nullptr, heap, false, 0x4000);

    CustomCurveXmlWriter writer(document);
    writer.write(*this, heap);
    writer.saveToHostFile(getObjName(), heap, flag);

    heap->destroy();
}

}  // namespace aal
