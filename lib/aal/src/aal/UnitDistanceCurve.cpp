#include "aal/UnitDistanceCurve.h"

// sead::TextWriter exposes no accessors for the font, scale and colour it draws text with, so the
// members are opened up for this translation unit.
#define private public
#include <devenv/seadFontMgr.h>
#include <gfx/seadTextWriter.h>
#undef private

#include <heap/seadExpHeap.h>
#include <math/seadMathCalcCommon.h>

#include "Game/seadXmlDocument.h"
#include "aal/AttenuationCulling.h"
#include "aal/AttenuationMgr.h"
#include "aal/Attenuator.h"
#include "aal/Curve3DDrawArg.h"
#include "aal/DebugDrawer.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"
#include "aal/UnitDistanceCurve3DDraw.h"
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

// Set in Curve3DDrawArg::flags when the graph is drawn in world space.
constexpr u8 cDraw3DFlag = 0x10;

// Colors of the debug graph, taken from the original's constants.
const sead::Color4f cBorderColor(0.5f, 0.5f, 0.5f, 1.0f);
const sead::Color4f cGridColor(0.6f, 0.6f, 0.6f, 1.0f);
const sead::Color4f cValueLineColor(0.0f, 0.6f, 0.0f, 1.0f);
const sead::Color4f cHoldLineColor(0.8f, 0.5f, 0.3f, 1.0f);
const sead::Color4f cCullingColor(0.2f, 0.2f, 1.0f, 1.0f);
const sead::Color4f cCurveColor(0.8f, 0.8f, 0.3f, 1.0f);
const sead::Color4f cCulledColor(0.2f, 0.2f, 1.0f, 1.0f);
const sead::Color4f cMarkerColor(1.0f, 0.0f, 0.0f, 1.0f);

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

f32 UnitDistanceCurve::getCullingStartDistance() const {
    return mCullingStartDistance;
}

void UnitDistanceCurve::draw3DGraph(sead::DrawContext* context, const sead::Camera& camera,
                                    const sead::Projection& projection,
                                    const sead::Viewport& viewport,
                                    const Curve3DDrawArg* arg) const {
    if (arg->flags & cDraw3DFlag)
        UnitDistanceCurve3DDraw::draw3DGraph(*this, context, camera, projection, viewport, arg);
    else
        UnitDistanceCurve3DDraw::drawScreenSpaceGraph(*this, context, camera, projection, viewport,
                                                      arg);
}

// NON_MATCHING: the curve's shared graph parameters are copied field by field and the argument
// structure is copied as one block instead of the original's member-wise copy, and the constant
// graph colors are addressed as file-scope constants rather than as stack temporaries, so
// registers and stack slots are allocated differently; the computed values are identical.
void UnitDistanceCurve::drawGraph(sead::DrawContext* context, sead::TextWriter* writer,
                                  const DrawGraphArg* arg) const {
    if (arg == nullptr && !mDrawGraph)
        return;

    DrawGraphArg graph;

    bool drawBackground;
    if (arg != nullptr) {
        graph.range = arg->range;
        graph.posX = arg->posX;
        graph.posY = arg->posY;
        graph.width = arg->width;
        graph.height = arg->height;
        graph.gridX = arg->gridX;
        graph.gridY = arg->gridY;
        graph.graph = arg->graph;
        drawBackground = graph.graph.drawBackground;
    } else {
        graph.range = mGraphRange;
        graph.posX = mGraphPosX;
        graph.posY = mGraphPosY;
        graph.width = mGraphWidth;
        graph.height = mGraphHeight;
        graph.gridX = mGraphGridX;
        graph.gridY = mGraphGridY;
        graph.graph.sampleCount = mGraphSampleCount;
        graph.graph.markerRadius = mGraphMarkerRadius;
        graph.graph.textColor = mGraphTextColor;
        graph.graph.backgroundColor = mGraphBackgroundColor;
        graph.graph.markerDistance = mGraphMarkerDistance;
        graph.graph.cullingDistance = mGraphCullingDistance;
        graph.graph.cullingMargin = mGraphCullingMargin;
        graph.graph.drawBackground = mGraphDrawBackground;
        graph.graph.drawCurve = mGraphDrawCurve;
        graph.graph.drawText = mGraphDrawText;

        if (!mUseOwnGraphParam) {
            AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
            graph.range = mgr->mGraphRange;
            graph.posX = mgr->mGraphPos.x;
            graph.posY = mgr->mGraphPos.y;
            graph.width = mgr->mGraphSize.x;
            graph.height = mgr->mGraphSize.y;
            graph.gridX = mgr->mGraphGridX;
            graph.gridY = mgr->mGraphGridY;
            graph.graph.sampleCount = mgr->mGraphSampleCount;
            graph.graph.markerRadius = mgr->mGraphMarkerRadius;
            graph.graph.textColor = mgr->mGraphTextColor;
            graph.graph.backgroundColor = mgr->mGraphBackgroundColor;
            graph.graph.drawCurve = mgr->mGraphDrawCurve;
            graph.graph.drawText = mgr->mGraphDrawText;
        }

        drawBackground = graph.graph.drawBackground && !mUseOwnGraphParam;
    }

    DebugDrawer drawer(writer);
    drawer.begin(context);

    if (drawBackground) {
        SystemAccessor::getAttenuationMgr()->drawGraphBackground(&drawer);
    } else {
        drawer.drawRect({graph.posX, graph.posY}, {graph.width, graph.height},
                        graph.graph.backgroundColor, false, cBorderColor);

        if (graph.width > 0.0f) {
            const f32 step = graph.gridX / graph.range * graph.width;
            for (f32 x = 0.0f; x < graph.width; x += step)
                drawer.drawLine({graph.posX + x, graph.posY},
                                {graph.posX + x, graph.posY + graph.height}, cGridColor);
        }
        drawer.drawLine({graph.posX + graph.width, graph.posY},
                        {graph.posX + graph.width, graph.posY + graph.height}, cGridColor);

        if (graph.height > 0.0f) {
            const f32 step = graph.gridY * graph.height;
            for (f32 y = 0.0f; y < graph.height; y += step)
                drawer.drawLine({graph.posX, graph.posY + y},
                                {graph.posX + graph.width, graph.posY + y}, cGridColor);
        }
        drawer.drawLine({graph.posX, graph.posY + graph.height},
                        {graph.posX + graph.width, graph.posY + graph.height}, cGridColor);
    }

    if (graph.graph.drawCurve) {
        drawer.drawLine(
            {graph.posX, graph.posY},
            {graph.posX + graph.width, graph.posY + graph.height * (1.0f - mStartValue)},
            cValueLineColor);
        drawer.drawLine({graph.posX, graph.posY},
                        {graph.posX + graph.width, graph.posY + graph.height * (1.0f - mEndValue)},
                        cValueLineColor);
    }
    if (graph.graph.drawCurve) {
        const f32 x = graph.width * mHoldDistance / graph.range + graph.posX;
        drawer.drawLine({x, graph.posY}, {x, graph.posY + graph.height}, cHoldLineColor);
    }

    f32 cullingDistance = graph.graph.cullingDistance;
    f32 cullingMargin = graph.graph.cullingMargin;
    if (arg == nullptr && mShowAttenuator) {
        Attenuator* attenuator = SystemAccessor::getAttenuationMgr()->getAttenuator(mAttenuatorId);
        if (attenuator != nullptr && attenuator->mAttenuationCulling != nullptr) {
            cullingDistance = attenuator->mAttenuationCulling->getCullingDistance();
            cullingMargin = attenuator->mAttenuationCulling->getCullingMargin();
        }
    }

    f32 cullingStart = mCullingStartDistance;
    if (mCullingStartDistance > 0.0f)
        cullingDistance = cullingMargin + mCullingStartDistance;
    else
        cullingStart = cullingDistance - cullingMargin;

    if (graph.graph.drawCurve && cullingDistance > 0.0f) {
        const f32 distanceX = graph.posX + graph.width * cullingDistance / graph.range;
        const f32 startX = graph.posX + graph.width * cullingStart / graph.range;
        drawer.drawLine({distanceX, graph.posY}, {distanceX, graph.posY + graph.height},
                        cCullingColor);
        drawer.drawLine({startX, graph.posY}, {startX, graph.posY + graph.height}, cCullingColor);
    }

    const f32 initialY = graph.height * (1.0f - interpolate(0.0f));
    if (graph.graph.sampleCount > 0) {
        f32 prevX = 0.0f;
        f32 prevY = initialY;
        for (s32 i = 1; i <= graph.graph.sampleCount; ++i) {
            const f32 ratio = static_cast<f32>(i) / static_cast<f32>(graph.graph.sampleCount);
            f32 value = interpolate(ratio * graph.range);
            sead::Color4f color = cCurveColor;
            if (cullingDistance > 0.0f) {
                const f32 gain = AttenuationCulling::calcCullingGain(
                    ratio * graph.range, cullingDistance, cullingMargin);
                if (gain < 1.0f) {
                    value *= gain;
                    color = cCulledColor;
                }
            }

            const f32 x = ratio * graph.width;
            const f32 y = (1.0f - value) * graph.height;
            drawer.drawLine({prevX + graph.posX, prevY + graph.posY},
                            {x + graph.posX, y + graph.posY}, color);
            prevX = x;
            prevY = y;
        }
    }

    f32 markerValue = interpolate(graph.graph.markerDistance);
    if (cullingDistance > 0.0f)
        markerValue *= AttenuationCulling::calcCullingGain(graph.graph.markerDistance,
                                                           cullingDistance, cullingMargin);

    if (graph.graph.drawCurve) {
        const f32 x = graph.width * graph.graph.markerDistance / graph.range + graph.posX;
        drawer.drawLine({x, graph.posY}, {x, graph.posY + graph.height}, cMarkerColor);
        drawer.drawFilledCircle({x, graph.posY + (1.0f - markerValue) * graph.height},
                                graph.graph.markerRadius, cMarkerColor);
    }

    drawer.end();

    if (graph.graph.drawText) {
        writer->beginDraw();
        writer->setCursorFromTopLeft({graph.posX, graph.posY + graph.height});
        writer->mColor = graph.graph.textColor;
        writer->mScale.set(1.0f, 1.0f);
        writer->printf("(range : %.3f - %.3f)\n", mStartValue, mEndValue);
        writer->printf("hold dist   : %.3f\n", mHoldDistance);
        writer->printf("unit dist   : %.3f\n", mUnitDistance);
        writer->printf("decay ratio : %.3f\n", mDecayRatio);
        if (cullingDistance > 0.0f) {
            writer->setCursorFromTopLeft(
                {graph.posX + graph.width * 0.3f, graph.posY + graph.height});
            writer->printf("culling start : %.3f\n", cullingStart);
            writer->printf("culling dist  : %.3f\n", cullingDistance);
            writer->printf("(mergin)      : %.3f\n", cullingMargin);
        }
        writer->setCursorFromTopLeft({graph.posX + graph.width * 0.7f, graph.posY + graph.height});
        writer->printf("(value per grid)\n");
        writer->printf("X: %.3f\n", graph.gridX);
        writer->printf("Y: %.3f\n", graph.gridY);
        writer->setCursorFromTopLeft(
            {graph.posX + graph.width * graph.graph.markerDistance / graph.range,
             graph.posY - writer->mFont->getHeight() * writer->mScale.y});
        writer->printf("(%.3f, %.3f)", graph.graph.markerDistance, markerValue);
        writer->setCursorFromTopLeft(
            {graph.posX + graph.width - writer->mFont->getCharWidth('W') * writer->mScale.x * 8.0f,
             graph.posY + graph.height});
        writer->printf("(max X)\n");
        writer->printf("%.3f", graph.range);
        writer->endDraw();
    }
}

}  // namespace aal
