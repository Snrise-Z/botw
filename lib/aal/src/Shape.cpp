#include "aal/Shape.h"

#include <cstddef>
#include <prim/seadScopedLock.h>

#include "aal/Listener.h"
#include "aal/ShapeMgr.h"
#include "aal/SpatialCalculator.h"
#include "aal/SystemAccessor.h"

namespace aal {

// NON_MATCHING: The inlined NamedObj constructor initializes its name and the base type
// information in a different order before assigning the supplied string.
Shape::Shape(const sead::SafeStringBase<char>& name)
    : NamedObj(name), mMatrix(sead::Matrix34f::ident), mPositionOffset(sead::Vector3f::zero) {
    mSpatialCalculatorList.initOffset(offsetof(SpatialCalculator, mShapeListNode));
}

Shape::~Shape() = default;

void Shape::destroy() {
    {
        sead::ScopedLock<sead::CriticalSection> lock(&mCriticalSection);
        // Each detach removes the current node from this list.
        for (auto& calculator : mSpatialCalculatorList.robustRange())
            calculator.detachShape(true);
        mSpatialCalculatorList.clear();
    }
    SystemAccessor::getShapeMgr()->removeShape(this);
    delete this;
}

void Shape::setPosition(const sead::Vector3f& position) {
    if (mFlags.isOffBit(0))
        mMatrix.setTranslation(position);
}

static void applyActorMatrix(sead::Matrix34f& target, const sead::Matrix34f& matrix, bool position,
                             bool rotation) {
    if (position) {
        if (!rotation)
            target.setTranslation(matrix.getTranslation());
        else
            target = matrix;
    } else if (rotation) {
        const sead::Vector3f translation = target.getTranslation();
        target = matrix;
        target.setTranslation(translation);
    }
}

void Shape::setRotate(const sead::Matrix34f& matrix) {
    if (mFlags.isOffBit(1))
        applyActorMatrix(mMatrix, matrix, false, true);
}

void Shape::setRotate(const sead::Vector3f& rotate) {
    sead::Matrix34f matrix;
    matrix.makeR(rotate);
    setRotate(matrix);
}

// NON_MATCHING: The full-matrix copy and translation-only blocks are laid out in the opposite
// order. Both control bits select the same four updates, including preserving translation when
// only rotation changes.
void Shape::setActorMatrix(const sead::Matrix34f& matrix) {
    applyActorMatrix(mMatrix, matrix, mFlags.isOffBit(0), mFlags.isOffBit(1));
}

bool Shape::calcPositionByListener(const Listener& listener, sead::Vector3f* out) const {
    if (!out)
        return false;

    sead::Vector3f position;
    listener.mMatrix.getTranslation(position);
    calcPosition(position, out);
    return true;
}

bool Shape::calcPositionForAngle(const Listener& listener, sead::Vector3f* out) const {
    if (!out)
        return false;

    sead::Vector3f position;
    if (listener.mUseCameraForAngle)
        position = listener.mCameraPosition;
    else
        listener.mMatrix.getTranslation(position);
    calcPosition(position, out);
    return true;
}

bool Shape::calcUnifiablePositions(const Listener& listener, sead::Vector3f* localPos,
                                   sead::Vector3f* anglePos) {
    sead::Vector3f position;
    if (!calcPositionByListener(listener, &position))
        return false;
    listener.calcLocalPosition(localPos, position);

    if (usesSeparateAnglePosition()) {
        sead::Vector3f anglePosition;
        if (!calcPositionForAngle(listener, &anglePosition))
            return false;
        listener.calcLocalPositionForAngle(anglePos, anglePosition);
    } else if (listener.mUseCameraForAngle) {
        listener.calcLocalPositionForAngle(anglePos, position);
    } else {
        *anglePos = *localPos;
    }
    return true;
}

void Shape::getPositionWithOffset(sead::Vector3f* out) const {
    out->setMul(mMatrix, mPositionOffset);
}

void Shape::attachSpatialCalculator_(SpatialCalculator* calculator) {
    if (!calculator || mSpatialCalculatorList.isNodeLinked(calculator))
        return;
    sead::ScopedLock<sead::CriticalSection> lock(&mCriticalSection);
    mSpatialCalculatorList.pushBack(calculator);
}

void Shape::detachSpatialCalculator_(SpatialCalculator* calculator) {
    if (!calculator)
        return;
    sead::ScopedLock<sead::CriticalSection> lock(&mCriticalSection);
    if (mSpatialCalculatorList.indexOf(calculator) >= 0)
        mSpatialCalculatorList.erase(calculator);
}

void Shape::setActorMatrixFromSpatialCalculator_(const sead::Matrix34f& matrix) {
    applyActorMatrix(mMatrix, matrix, mFlags.isOnBit(0), mFlags.isOnBit(1));
}

}  // namespace aal
