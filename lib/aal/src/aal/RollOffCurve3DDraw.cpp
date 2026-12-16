#include "aal/RollOffCurve3DDraw.h"

#include <gfx/seadColor.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadRay.h>
#include <prim/seadSafeString.h>

// sead::TextWriter exposes no accessors for the cursor, scale and colour it draws text with, so
// the members are opened up for this translation unit.
#define private public
#include <gfx/seadTextWriter.h>
#undef private

#include <gfx/seadPrimitiveRenderer.h>

#include "aal/AttenuationCulling.h"
#include "aal/Curve3DDrawArg.h"
#include "aal/DebugDrawUtil.h"
#include "aal/RollOffCurve.h"
#include "aal/Settings.h"
#include "aal/SystemAccessor.h"

namespace aal {

namespace {

// Set in Curve3DDrawArg::flags when the graph is kept inside the viewport.
constexpr u8 cClampToViewportFlag = 0x20;
// Set in Curve3DDrawArg::flags when the reference distance is labelled as well.
constexpr u8 cShowRefDistanceFlag = 0x40;

// Radius of the sphere that marks the sampled value of the curve.
constexpr f32 cMarkerRadius = 0.0075f;

/// Projects a position of the graph onto the plane in front of the camera that the graph is
/// drawn on. @a depth is the distance of that plane from the camera.
sead::Vector3f projectToWorld(const sead::Viewport& viewport, const sead::Projection& projection,
                              const sead::Camera& camera, sead::Vector2f screenPos, f32 depth) {
    sead::Ray<sead::Vector3f> ray;
    viewport.unprojectRay(&ray, screenPos, projection, camera);
    return ray.mOrigin + ray.mDirection * depth;
}

/// Moves a label that is closer than 20 pixels to the top edge of the graph down to that edge.
f32 clampLabelOffset(f32 offset) {
    if (offset < 20.0f)
        offset += 20.0f - offset;
    return offset;
}

}  // namespace

void RollOffCurve3DDraw::drawScreenSpaceGraph(const RollOffCurve& curve, sead::DrawContext* context,
                                              const sead::Camera& camera,
                                              const sead::Projection& projection,
                                              const sead::Viewport& viewport,
                                              const Curve3DDrawArg* arg) {
    draw3DGraph(curve, context, camera, projection, viewport, arg);
}

// NON_MATCHING: same logic and call sequence; the compiler emits a call to sqrtf where the original
// computed the square root inline, lays the two value label branches out in a different order and
// keeps the graph parameters in different registers and stack slots, and it calls the (empty)
// destructor of the local text writer, which the original omits.
void RollOffCurve3DDraw::draw3DGraph(const RollOffCurve& curve, sead::DrawContext* context,
                                     const sead::Camera& camera, const sead::Projection& projection,
                                     const sead::Viewport& viewport, const Curve3DDrawArg* arg) {
    sead::TextWriter::setupGraphics(context);

    sead::Vector3f cameraPos;
    camera.getWorldPosByMatrix(&cameraPos);

    // The graph is drawn on the plane that goes through the far corner of the viewport.
    const sead::Vector2f corner(1.0f, 1.0f);
    sead::Vector2f cornerPos;
    viewport.project(&cornerPos, corner);
    sead::Vector3f cornerWorldPos;
    viewport.unproject(&cornerWorldPos, cornerPos, projection, camera);
    const f32 depth = (cornerWorldPos - cameraPos).length() * 1.01f;

    // The graph starts at the projection of the corner of the bounding box of the curve owner.
    sead::Vector3f posMinCamera;
    camera.worldPosToCameraPosByMatrix(&posMinCamera, arg->posMin);
    sead::Vector2f origin;
    projection.project(&origin, posMinCamera, viewport);

    if (arg->flags & cClampToViewportFlag) {
        const f32 halfWidth = viewport.getSizeX() * 0.5f;
        origin.x =
            sead::Mathf::clamp(origin.x, 10.0f - halfWidth, halfWidth - arg->graphWidth - 60.0f);

        const f32 halfHeight = viewport.getSizeY() * 0.5f;
        origin.y =
            sead::Mathf::clamp(origin.y, 20.0f - halfHeight, halfHeight - arg->graphHeight - 60.0f);
    }

    sead::PrimitiveDrawer drawer(context);
    DebugDrawUtil::initializePrimitiveDrawer(&drawer, camera, projection);
    drawer.begin();

    // The horizontal axis of the graph shows the distance in metres, the vertical axis the value
    // of the curve with 1 at the top of the graph.
    auto toScreenPos = [&](f32 distanceRatio, f32 value) {
        return sead::Vector2f(origin.x + distanceRatio * arg->graphWidth,
                              origin.y + value * arg->graphHeight);
    };
    auto drawGraphLine = [&](f32 fromDistanceRatio, f32 fromValue, f32 toDistanceRatio, f32 toValue,
                             const sead::Color4f& color) {
        drawer.drawLine(projectToWorld(viewport, projection, camera,
                                       toScreenPos(fromDistanceRatio, fromValue), depth),
                        projectToWorld(viewport, projection, camera,
                                       toScreenPos(toDistanceRatio, toValue), depth),
                        color);
    };

    drawGraphLine(0.0f, 0.0f, 0.0f, 1.0f, arg->color2);
    drawGraphLine(0.0f, 0.0f, 1.0f, 0.0f, arg->color2);
    drawGraphLine(1.0f, 1.0f, 0.0f, 1.0f, arg->color2);
    drawGraphLine(1.0f, 1.0f, 1.0f, 0.0f, arg->color2);

    // The distance at which the graph is fully drawn.
    const Settings* settings = SystemAccessor::getSettings();
    const f32 currentDistance = (arg->posMax - arg->posMin).length() / settings->mLengthPerMeter;
    const f32 currentRatio = currentDistance / arg->range;
    drawGraphLine(currentRatio, 0.0f, currentRatio, 1.0f, arg->color3);

    const f32 distanceSpan = arg->range - curve.getRefDistance();
    f32 prevValue = curve.interpolate(0.0f);

    f32 cullingDistance;
    if (curve.getCullingStartDistance() > 0.0f)
        cullingDistance = curve.getCullingStartDistance() + arg->cullingMargin;
    else
        cullingDistance = arg->cullingDistance;

    if (arg->sampleCount >= 0) {
        f32 prevDistance = 0.0f;
        for (s32 i = 0; i <= arg->sampleCount; ++i) {
            const f32 distance = curve.getRefDistance() + distanceSpan * static_cast<f32>(i) /
                                                              static_cast<f32>(arg->sampleCount);
            f32 value = curve.interpolate(distance);

            sead::Color4f color = arg->color0;
            if (cullingDistance > 0.0f) {
                const f32 gain = AttenuationCulling::calcCullingGain(distance, cullingDistance,
                                                                     arg->cullingMargin);
                if (gain < 1.0f) {
                    value *= gain;
                    color = arg->color1;
                }
            }

            drawGraphLine(prevDistance / arg->range, prevValue, distance / arg->range, value,
                          color);

            prevValue = value;
            prevDistance = distance;
        }
    }

    // Marks the value of the curve at the current distance. The position of the marker is scaled
    // by the two distances of the argument.
    f32 markerDistance = 0.0f;
    f32 markerValue = 0.0f;
    if (arg->distance0 < 1.0f || arg->distance1 < 1.0f) {
        markerDistance = currentDistance * arg->distance0;
        markerValue = curve.interpolate(markerDistance);

        drawer.drawSphere4x8(
            projectToWorld(viewport, projection, camera,
                           toScreenPos(currentRatio * arg->distance0, markerValue * arg->distance1),
                           depth),
            cMarkerRadius, sead::Color4f::cYellow);

        const sead::Vector2f valuePos =
            toScreenPos(currentRatio, curve.interpolate(currentDistance));
        drawer.drawLine(
            projectToWorld(viewport, projection, camera, valuePos, depth),
            projectToWorld(viewport, projection, camera,
                           toScreenPos(currentRatio * arg->distance0, markerValue * arg->distance1),
                           depth),
            sead::Color4f::cYellow);
    }

    drawer.end();

    sead::TextWriter writer(context, &viewport);
    sead::TextWriter::setupGraphics(context);
    writer.beginDraw();
    writer.mColor = arg->textColor;
    writer.mScale.set(1.2f, 1.2f);

    sead::FixedSafeString<128> text;

    // Each label is drawn twice: once in black, slightly offset, and once in the text colour.
    auto printLabel = [&](const sead::Vector2f& pos) {
        writer.mColor = sead::Color4f::cBlack;
        writer.mCursor = pos + sead::Vector2f(2.0f, -2.0f);
        writer.printImpl_(text.cstr(), -1, true, nullptr);

        writer.mColor = arg->textColor;
        writer.mCursor = pos;
        writer.printImpl_(text.cstr(), -1, true, nullptr);
    };

    const sead::Vector2f distancePos =
        origin + sead::Vector2f(currentRatio * arg->graphWidth, arg->graphHeight + 20.0f);
    text.format("%.2f m", currentDistance);
    printLabel(distancePos);

    f32 nameOffset = 40.0f;
    if (arg->flags & cShowRefDistanceFlag) {
        const sead::Vector2f refDistancePos =
            origin + sead::Vector2f(curve.getRefDistance() * arg->graphWidth / arg->range,
                                    arg->graphHeight + 40.0f);
        text.format("%.2f m", curve.getRefDistance());
        printLabel(refDistancePos);
        nameOffset = 60.0f;
    }

    if (arg->distance0 < 1.0f || arg->distance1 < 1.0f) {
        // The marker is drawn: label the value of the curve there together with the scale factors
        // that were applied to it.
        const sead::Vector2f valuePos =
            origin +
            sead::Vector2f(currentRatio * arg->distance0 * arg->graphWidth,
                           clampLabelOffset(markerValue * arg->distance1 * arg->graphHeight));
        sead::FixedSafeString<16> scaleText;
        if (arg->distance0 < 1.0f) {
            if (arg->distance1 < 1.0f)
                scaleText.format("%.2fm, x%.2f", markerDistance, arg->distance1);
            else
                scaleText.format("%.2fm", markerDistance);
        } else {
            scaleText.format("x%.2f", arg->distance1);
        }

        text.format("%.2f(%s)", markerValue * arg->distance1, scaleText.cstr());
        printLabel(valuePos);
    } else {
        f32 value = curve.interpolate(currentDistance);
        if (cullingDistance > 0.0f) {
            const f32 gain = AttenuationCulling::calcCullingGain(currentDistance, cullingDistance,
                                                                 arg->cullingMargin);
            if (gain < 1.0f)
                value *= gain;
        }

        const sead::Vector2f valuePos =
            origin + sead::Vector2f(currentRatio * arg->graphWidth,
                                    clampLabelOffset(value * arg->graphHeight));
        text.format("%.2f", value);
        printLabel(valuePos);
    }

    const sead::Vector2f rangePos = origin + sead::Vector2f(arg->graphWidth + 5.0f, 0.0f);
    text.format("%.2f m", arg->range);
    printLabel(rangePos);

    const sead::Vector2f namePos = origin + sead::Vector2f(0.0f, arg->graphHeight + nameOffset);
    text.format("%s", arg->name.cstr());
    printLabel(namePos);

    writer.endDraw();
}

}  // namespace aal
