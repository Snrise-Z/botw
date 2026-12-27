#include "Game/Actor/AI/behaviorXLinkCreateBase.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace uking::behavior {

XLinkCreateBase::XLinkCreateBase(const InitArg& arg) : OnStateXLinkCreate(arg) {}

XLinkCreateBase::~XLinkCreateBase() = default;

bool XLinkCreateBase::init_(sead::Heap* heap) {
    return OnStateXLinkCreate::init_(heap);
}

void XLinkCreateBase::enter() {
    OnStateXLinkCreate::enter();
    updateEmitterTransformBetweenPoints();
}

void XLinkCreateBase::updateEmitterTransformBetweenPoints() {
    if (!mEffect.isValid(0))
        return;

    // The original assumes both overrides write their outputs whenever the ELink is valid.
    // The base hooks do nothing, so an unwritten endpoint remains uninitialized.
    sead::Vector3f direction;
    sead::Vector3f start;
    getXLinkEndPos(&direction);
    getXLinkStartPos(&start);
    direction -= start;
    const f32 length = direction.normalize();

    const sead::Vector3f world_up(0.0f, 1.0f, 0.0f);
    const auto& axis = sead::Mathf::abs(direction.dot(world_up)) > 0.999f ?
                           sead::Vector3f(1.0f, 0.0f, 0.0f) :
                           world_up;
    sead::Vector3f right = axis.cross(direction);
    right.normalize();
    sead::Vector3f up = direction.cross(right);
    up.normalize();

    sead::Matrix34f mtx;
    mtx.setBase(0, right);
    mtx.setBase(1, up);
    mtx.setBase(2, direction);
    mtx.setTranslation(start);
    mEffect.setMtxELink(mtx, {1.0f, length, 1.0f});
}

void XLinkCreateBase::calc() {
    OnStateXLinkCreate::calc();
    updateEmitterTransformBetweenPoints();
}

void XLinkCreateBase::leave() {
    OnStateXLinkCreate::leave();
}

void XLinkCreateBase::loadParams() {
    OnStateXLinkCreate::loadParams();
}

}  // namespace uking::behavior
