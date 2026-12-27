#include "aal/RollOffCurve.h"

#include <basis/seadNew.h>
#include <heap/seadExpHeap.h>
#include <math/seadMathCalcCommon.h>

// sead::TextWriter exposes no accessors for the font and scale it draws text with, so the members
// are opened up for this translation unit.
#define private public
#include <devenv/seadFontMgr.h>
#include <gfx/seadTextWriter.h>
#undef private

#include "Game/seadXmlDocument.h"
#include "aal/AttenuationCulling.h"
#include "aal/AttenuationMgr.h"
#include "aal/Attenuator.h"
#include "aal/Curve3DDrawArg.h"
#include "aal/DebugDrawer.h"
#include "aal/RollOffCurve3DDraw.h"
#include "aal/RollOffCurveReader.h"
#include "aal/RollOffCurveStrategyExp.h"
#include "aal/RollOffCurveStrategyInv.h"
#include "aal/RollOffCurveStrategyLinear.h"
#include "aal/RollOffCurveXmlReader.h"
#include "aal/RollOffCurveXmlWriter.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"

namespace aal {

namespace {

// Set in Curve3DDrawArg::flags when the graph is drawn in world space.
constexpr u8 cDraw3DFlag = 0x10;

// Colors of the debug graph.
const sead::Color4f cBorderColor(0.5f, 0.5f, 0.5f, 1.0f);
const sead::Color4f cGridColor(0.6f, 0.6f, 0.6f, 1.0f);
const sead::Color4f cRefDistanceLineColor(0.8f, 0.5f, 0.3f, 1.0f);
const sead::Color4f cMaxDistanceLineColor(0.0f, 0.8f, 0.8f, 1.0f);
const sead::Color4f cCullingColor(0.2f, 0.2f, 1.0f, 1.0f);
const sead::Color4f cCurveColor(0.8f, 0.8f, 0.3f, 1.0f);
const sead::Color4f cCulledColor(0.2f, 0.2f, 1.0f, 1.0f);
const sead::Color4f cMarkerColor(1.0f, 0.0f, 0.0f, 1.0f);

}  // namespace

RollOffCurve::RollOffCurve(const sead::SafeString& name) : Curve(name) {
    mStrategy = nullptr;
    mRefDistance = 1.0f;
    mMaxDistance = 0.0f;
    mRollOffFactor = 1.0f;
    mStartValue = 1.0f;
    mIncreaseMode = false;
    mCullingStartDistance = 0.0f;
    mPreCalcFactor = 0.0f;
    mRollOffModel = RollOffModel::None;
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
    mGraphTextColor = sead::Color4f::cWhite;
    mGraphBackgroundColor = sead::Color4f(0.1f, 0.1f, 0.1f, 0.5f);
    mGraphMarkerDistance = 0.0f;
    mGraphCullingDistance = 0.0f;
    mGraphCullingMargin = 0.0f;
    mGraphDrawBackground = true;
    mGraphDrawCurve = true;
    mGraphDrawText = true;
    mGraphTextScale = 0.1f;
    mAttenuatorId = 0;
    mShowAttenuator = false;
}

RollOffCurve::~RollOffCurve() {}

f32 RollOffCurve::interpolate(f32 param) const {
    if (mStrategy == nullptr)
        return mStartValue;

    const f32 maxDistance = mMaxDistance == 0.0f ? sead::Mathf::maxNumber() : mMaxDistance;
    f32 value = mStrategy->calc(param, mRefDistance, maxDistance, mRollOffFactor, mPreCalcFactor);

    if (mIncreaseMode)
        value = 1.0f - value * (1.0f - mStartValue);
    else
        value = value * mStartValue;

    if (value < 0.0f)
        value = 0.0f;
    else if (value > 1.0f)
        value = 1.0f;
    return value;
}

void RollOffCurve::createAndSetStrategy(RollOffModel model, sead::Heap* heap) {
    mRollOffModel = model;

    IRollOffCurveStrategy* strategy = nullptr;
    switch (model) {
    case RollOffModel::Inverse:
        strategy = new (heap, 8) RollOffCurveStrategyInv;
        break;
    case RollOffModel::Linear:
        strategy = new (heap, 8) RollOffCurveStrategyLinear;
        break;
    case RollOffModel::Exp:
        strategy = new (heap, 8) RollOffCurveStrategyExp;
        break;
    case RollOffModel::None:
        break;
    }

    mStrategy = strategy;
    if (mStrategy != nullptr)
        mPreCalcFactor = mStrategy->calcPreCalcFactor(mRefDistance, mMaxDistance, mRollOffFactor);
}

void RollOffCurve::setRefDistance(f32 distance) {
    if (distance > 0.0f) {
        mRefDistance = distance;
        if (mStrategy != nullptr)
            mPreCalcFactor =
                mStrategy->calcPreCalcFactor(mRefDistance, mMaxDistance, mRollOffFactor);
    }
}

void RollOffCurve::setMaxDistance(f32 distance) {
    if (distance >= 0.0f) {
        mMaxDistance = distance;
        if (mStrategy != nullptr)
            mPreCalcFactor =
                mStrategy->calcPreCalcFactor(mRefDistance, mMaxDistance, mRollOffFactor);
    }
}

void RollOffCurve::setRollOffFactor(f32 factor) {
    if (factor >= 0.0f) {
        mRollOffFactor = factor;
        if (mStrategy != nullptr)
            mPreCalcFactor =
                mStrategy->calcPreCalcFactor(mRefDistance, mMaxDistance, mRollOffFactor);
    }
}

void RollOffCurve::setupFromResourceReader(const RollOffCurveReader& reader, sead::Heap* heap) {
    if (!reader.isValid())
        return;

    createAndSetStrategy(reader.getRollOffModel(), heap);

    setRefDistance(reader.getRefDistance());
    setMaxDistance(reader.getMaxDistance());
    setRollOffFactor(reader.getRollOffFactor());
    setStartValue_(reader.getStartValue());
    mIncreaseMode = reader.isIncreaseMode();
    setCullingStartDistance_(reader.getCullingStartDistance());
}

void RollOffCurve::draw3DGraph(sead::DrawContext* context, const sead::Camera& camera,
                               const sead::Projection& projection, const sead::Viewport& viewport,
                               const Curve3DDrawArg* arg) const {
    if (arg->flags & cDraw3DFlag)
        RollOffCurve3DDraw::draw3DGraph(*this, context, camera, projection, viewport, arg);
    else
        RollOffCurve3DDraw::drawScreenSpaceGraph(*this, context, camera, projection, viewport, arg);
}

// NON_MATCHING: the original copies the curve's shared graph parameters into the local argument
// as a single block while this build copies them field by field, and the constant graph colors
// are addressed differently, so registers and stack slots are allocated differently; the drawn
// result is identical.
void RollOffCurve::drawGraph(sead::DrawContext* context, sead::TextWriter* writer,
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
        const f32 x = graph.posX + graph.width * mRefDistance / graph.range;
        drawer.drawLine({x, graph.posY}, {x, graph.posY + graph.height}, cRefDistanceLineColor);
    }
    if (graph.graph.drawCurve && mMaxDistance > 0.0f) {
        const f32 x = graph.posX + graph.width * mMaxDistance / graph.range;
        drawer.drawLine({x, graph.posY}, {x, graph.posY + graph.height}, cMaxDistanceLineColor);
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
            const f32 distance = ratio * graph.range;
            f32 value = interpolate(distance);
            sead::Color4f color = cCurveColor;
            if (cullingDistance > 0.0f) {
                const f32 gain =
                    AttenuationCulling::calcCullingGain(distance, cullingDistance, cullingMargin);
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
        const f32 x = graph.posX + graph.width * graph.graph.markerDistance / graph.range;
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
        writer->printf("ref dist : %.3f\n", mRefDistance);
        writer->printf("max dist : %.3f\n", mMaxDistance);
        writer->printf("rolloff  : %.3f\n", mRollOffFactor);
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

void RollOffCurve::saveToXmlDocument(bool flag) {
    sead::Heap* heap = sead::ExpHeap::create(0, "rolloff_curve_xml", System::instance()->getHeap(),
                                             8, sead::Heap::cHeapDirection_Forward, false);
    sead::XmlDocument* document = sead::XmlDocument::create(nullptr, heap, false, 0x4000);

    RollOffCurveXmlWriter writer(document);
    writer.write(*this, heap);
    writer.saveToHostFile(getObjName(), heap, flag);

    heap->destroy();
}

void RollOffCurve::loadFromXmlDocument(const sead::SafeString& path) {
    sead::Heap* heap =
        sead::ExpHeap::create(0x100000, "rolloff_curve_reader", System::instance()->getHeap(), 8,
                              sead::Heap::cHeapDirection_Reverse, false);

    {
        RollOffCurveXmlReader reader(getObjName(), path, heap);
        if (reader.isLoaded()) {
            // Unlike initial resource setup, reloading updates the parameters before replacing
            // the current strategy.
            setRefDistance(reader.getRefDistance());
            setMaxDistance(reader.getMaxDistance());
            setRollOffFactor(reader.getRollOffFactor());
            setStartValue_(reader.getStartValue());
            mIncreaseMode = reader.isIncreaseMode();
            setCullingStartDistance_(reader.getCullingStartDistance());

            if (mStrategy != nullptr) {
                delete mStrategy;
                mStrategy = nullptr;
            }
            createAndSetStrategy(reader.getRollOffModel(), System::instance()->getHeap());
        }
    }

    heap->destroy();
}

f32 RollOffCurve::getCullingStartDistance() const {
    return mCullingStartDistance;
}

}  // namespace aal
