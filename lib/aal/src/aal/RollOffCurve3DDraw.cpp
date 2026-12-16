#include "aal/RollOffCurve3DDraw.h"

#include <gfx/seadPrimitiveRenderer.h>
#include <math/seadMathCalcCommon.h>

// sead::TextWriter exposes no accessors for the cursor, scale and colour it draws text with, so
// the members are opened up for this translation unit.
#define private public
#include <gfx/seadTextWriter.h>
#undef private

#include "KingSystem/Utils/seadRay.h"

#include "aal/AttenuationCulling.h"
#include "aal/Curve3DDrawArg.h"
#include "aal/DebugDrawUtil.h"
#include "aal/RollOffCurve.h"
#include "aal/Settings.h"
#include "aal/SystemAccessor.h"

namespace aal {

namespace {

// Set in Curve3DDrawArg::flags to keep the graph inside the viewport.
constexpr u8 cClampToScreenFlag = 0x20;
// Set in Curve3DDrawArg::flags to print the curve's reference distance.
constexpr u8 cDrawRefDistanceFlag = 0x40;

// Offset between the black drop shadow and the text it is drawn under.
constexpr f32 cShadowOffset = 2.0f;

const sead::Color4f cShadowColor(0.0f, 0.0f, 0.0f, 1.0f);
const sead::Color4f cMarkerColor(1.0f, 1.0f, 0.0f, 1.0f);

// Returns the point on the viewport ray through @a screenPos that is @a distance away from the
// camera.
sead::Vector3f calcWorldPos(const sead::Viewport& viewport, const sead::Camera& camera,
                            const sead::Projection& projection, f32 distance,
                            const sead::Vector2f& screenPos) {
    sead::Ray<sead::Vector3f> ray;
    viewport.unprojectRay(&ray, screenPos, projection, camera);
    return ray.getPoint(distance);
}

// Draws a line between the world positions corresponding to two screen positions.
void drawScreenLine(sead::PrimitiveDrawer* drawer, const sead::Viewport& viewport,
                    const sead::Camera& camera, const sead::Projection& projection, f32 distance,
                    const sead::Vector2f& from, const sead::Vector2f& to,
                    const sead::Color4f& color) {
    drawer->drawLine(calcWorldPos(viewport, camera, projection, distance, from),
                     calcWorldPos(viewport, camera, projection, distance, to), color);
}

}  // namespace

// NON_MATCHING: identical logic; the compiler assigns the many stack temporaries of this large
// function to different slots, chooses different registers for the viewport, projection and camera
// arguments, and schedules the loads of the shared zero and colour constants differently, so only
// register and stack slot assignment differ.
void RollOffCurve3DDraw::draw3DGraph(const RollOffCurve& curve, sead::DrawContext* context,
                                     const sead::Camera& camera, const sead::Projection& projection,
                                     const sead::Viewport& viewport, const Curve3DDrawArg* arg) {
    sead::TextWriter::setupGraphics(context);

    sead::Vector3f cameraPos;
    camera.getWorldPosByMatrix(&cameraPos);

    // Ray length: the distance from the camera to the far corner of the viewport, slightly
    // extended so that the graph is drawn just past the geometry it annotates.
    sead::Vector2f refScreen;
    viewport.project(&refScreen, sead::Vector2f(1.0f, 1.0f));
    sead::Vector3f refPos;
    viewport.unproject(&refPos, refScreen, projection, camera);
    const f32 rayDistance = (refPos - cameraPos).length() * 1.01f;

    // Screen position of the graph's lower-left corner.
    sead::Vector3f cameraSpaceGraphPos;
    camera.worldPosToCameraPosByMatrix(&cameraSpaceGraphPos, arg->posMin);
    sead::Vector2f screenPos;
    projection.project(&screenPos, cameraSpaceGraphPos, viewport);

    if (arg->flags & cClampToScreenFlag) {
        screenPos.x = sead::Mathf::clamp(screenPos.x, 10.0f - viewport.getHalfSizeX(),
                                         viewport.getHalfSizeX() - arg->graphSizeX - 60.0f);
        screenPos.y = sead::Mathf::clamp(screenPos.y, 20.0f - viewport.getHalfSizeY(),
                                         viewport.getHalfSizeY() - arg->graphSizeY - 60.0f);
    }

    sead::PrimitiveDrawer drawer(context);
    DebugDrawUtil::initializePrimitiveDrawer(&drawer, camera, projection);
    drawer.begin();

    // The rectangle that frames the graph is drawn from its four corners.
    drawScreenLine(&drawer, viewport, camera, projection, rayDistance, {screenPos.x, screenPos.y},
                   {screenPos.x, screenPos.y + arg->graphSizeY}, arg->color2);
    drawScreenLine(&drawer, viewport, camera, projection, rayDistance, {screenPos.x, screenPos.y},
                   {screenPos.x + arg->graphSizeX, screenPos.y}, arg->color2);
    drawScreenLine(&drawer, viewport, camera, projection, rayDistance,
                   {screenPos.x + arg->graphSizeX, screenPos.y + arg->graphSizeY},
                   {screenPos.x, screenPos.y + arg->graphSizeY}, arg->color2);
    drawScreenLine(&drawer, viewport, camera, projection, rayDistance,
                   {screenPos.x + arg->graphSizeX, screenPos.y + arg->graphSizeY},
                   {screenPos.x + arg->graphSizeX, screenPos.y}, arg->color2);

    // Horizontal scale: the world gets converted back to meters and then divided by the distance
    // that one grid cell represents.
    const Settings* settings = SystemAccessor::getSettings();
    const f32 range = (arg->posMax - arg->posMin).length() / settings->mLengthPerMeter;
    const f32 rangeRatio = range / arg->unitDistance;

    // Line marking the far end of the graph.
    const f32 rangeX = screenPos.x + rangeRatio * arg->graphSizeX;
    drawScreenLine(&drawer, viewport, camera, projection, rayDistance, {rangeX, screenPos.y},
                   {rangeX, screenPos.y + arg->graphSizeY}, arg->color3);

    const f32 span = arg->unitDistance - curve.getRefDistance();

    const f32 cullingStart = curve.getCullingStartDistance();
    f32 cullingDistance;
    if (cullingStart > 0.0f)
        cullingDistance = curve.getCullingStartDistance() + arg->cullingMargin;
    else
        cullingDistance = arg->cullingDistance;

    // Curve samples. The samples are laid out over the rectangle by scaling the distance with
    // unitDistance and the value with the graph's height.
    f32 prevDistance = 0.0f;
    f32 prevValue = curve.interpolate(0.0f);
    if (arg->sampleCount > 0) {
        for (s32 i = 0; i <= arg->sampleCount; ++i) {
            const f32 distance = curve.getRefDistance() +
                                 span * static_cast<f32>(i) / static_cast<f32>(arg->sampleCount);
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

            drawScreenLine(&drawer, viewport, camera, projection, rayDistance,
                           {screenPos.x + prevDistance / arg->unitDistance * arg->graphSizeX,
                            screenPos.y + prevValue * arg->graphSizeY},
                           {screenPos.x + distance / arg->unitDistance * arg->graphSizeX,
                            screenPos.y + value * arg->graphSizeY},
                           color);
            prevDistance = distance;
            prevValue = value;
        }
    }

    // Marker for the reference distance, if the graph is zoomed in enough.
    f32 markerValue = 1.0f;
    f32 markerRatio = 1.0f;
    f64 markerDistance = 0.0;
    if (arg->markerDistanceRatio < 1.0f || arg->markerValueRatio < 1.0f) {
        markerRatio = rangeRatio * arg->markerDistanceRatio;
        const f32 markerRange = range * arg->markerDistanceRatio;
        markerValue = arg->markerValueRatio * curve.interpolate(markerRange);
        markerDistance = static_cast<f64>(markerRange);

        const sead::Vector2f markerPos(screenPos.x + markerRatio * arg->graphSizeX,
                                       screenPos.y + markerValue * arg->graphSizeY);
        drawer.drawSphere4x8(calcWorldPos(viewport, camera, projection, rayDistance, markerPos),
                             0.0075f, cMarkerColor);

        const f32 markerLineValue = curve.interpolate(range);
        drawer.drawLine(calcWorldPos(viewport, camera, projection, rayDistance,
                                     {screenPos.x + rangeRatio * arg->graphSizeX,
                                      screenPos.y + markerLineValue * arg->graphSizeY}),
                        calcWorldPos(viewport, camera, projection, rayDistance, markerPos),
                        cMarkerColor);
    }

    drawer.end();

    // Labels. They are drawn with a black drop shadow.
    sead::TextWriter writer(context, &viewport);
    sead::TextWriter::setupGraphics(context);
    writer.beginDraw();
    writer.mScale.set(1.2f, 1.2f);

    const sead::Color4f& textColor = arg->textColor;
    auto printLabel = [&](const sead::SafeString& text, f32 x, f32 y) {
        writer.mColor = cShadowColor;
        writer.mCursor.set(x + cShadowOffset, y - cShadowOffset);
        writer.printImpl_(text.cstr(), -1, true, nullptr);
        writer.mColor = textColor;
        writer.mCursor.set(x, y);
        writer.printImpl_(text.cstr(), -1, true, nullptr);
    };

    {
        sead::FixedSafeString<128> text;
        text.format("%.2f m", range);
        printLabel(text, screenPos.x + rangeRatio * arg->graphSizeX,
                   screenPos.y + arg->graphSizeY + 20.0f);
    }

    if (arg->flags & cDrawRefDistanceFlag) {
        sead::FixedSafeString<128> text;
        text.format("%.2f m", curve.getRefDistance());
        printLabel(text, screenPos.x + curve.getRefDistance() / arg->unitDistance * arg->graphSizeX,
                   screenPos.y + arg->graphSizeY + 40.0f);
    }

    if (arg->markerDistanceRatio >= 1.0f && arg->markerValueRatio >= 1.0f) {
        f32 value = curve.interpolate(range);
        if (cullingDistance > 0.0f) {
            const f32 gain =
                AttenuationCulling::calcCullingGain(range, cullingDistance, arg->cullingMargin);
            if (gain < 1.0f)
                value *= gain;
        }

        sead::FixedSafeString<128> text;
        text.format("%.2f", value);
        printLabel(text, screenPos.x + rangeRatio * arg->graphSizeX,
                   screenPos.y + sead::Mathf::max(value * arg->graphSizeY, prevValue));
    } else {
        sead::FixedSafeString<16> sub;
        if (arg->markerDistanceRatio >= 1.0f)
            sub.format("x%.2f", arg->markerValueRatio);
        else if (arg->markerValueRatio >= 1.0f)
            sub.format("%.2fm", markerDistance);
        else
            sub.format("%.2fm, x%.2f", markerDistance, arg->markerValueRatio);

        sead::FixedSafeString<128> text;
        text.format("%.2f(%s)", markerValue, sub.cstr());
        printLabel(text, screenPos.x + markerRatio * arg->graphSizeX,
                   screenPos.y + sead::Mathf::max(markerValue * arg->graphSizeY, markerRatio));
    }

    {
        sead::FixedSafeString<128> text;
        text.format("%.2f m", arg->unitDistance);
        printLabel(text, screenPos.x + arg->graphSizeX + 5.0f, screenPos.y);
    }

    {
        sead::FixedSafeString<128> text;
        text.format("%s", arg->name.cstr());
        const f32 y =
            screenPos.y + arg->graphSizeY + ((arg->flags & cDrawRefDistanceFlag) ? 60.0f : 40.0f);
        printLabel(text, screenPos.x, y);
    }

    writer.endDraw();
}

}  // namespace aal
