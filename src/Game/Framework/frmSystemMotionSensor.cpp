#include "Game/Framework/frmSystem.h"

namespace uking::frm {

System::MotionSensor::MotionSensor() = default;

// NON_MATCHING: clang folds the reset flag address into the store at the shared return.
bool System::MotionSensor::validateMotionMtx(const sead::NinSixAxisSensorAddon::Sample& sample) {
    // A zero sum (including cancelling axes) or the identity basis indicates a reset.
    const auto sum = sample.axis_x + sample.axis_y + sample.axis_z;
    const bool reset = sum == sead::Vector3f(0.0f, 0.0f, 0.0f) ||
                       (sample.axis_x == sead::Vector3f::ex &&
                        sample.axis_y == sead::Vector3f::ey && sample.axis_z == sead::Vector3f::ez);
    if (reset) {
        mAngularVelocity.set(0.0f, 0.0f, 0.0f);
        mAxisX = sead::Vector3f::ex;
        mAxisY = sead::Vector3f::ey;
        mAxisZ = sead::Vector3f::ez;
        mMotionMtx.setBase(0, mAxisX);
        mMotionMtx.setBase(1, mAxisY);
        mMotionMtx.setBase(2, mAxisZ);
        mPrevMotionMtx = mMotionMtx;
    }

    mResetPrevMotionMtx = reset;
    return !reset;
}

f32 System::MotionSensor::getGyroAngularSpeed() const {
    sead::Vector3f angular_velocity;
    angular_velocity.setMul(mMotionMtx, mAngularVelocity);
    return angular_velocity.y * 360.0f / 30.0f;
}

}  // namespace uking::frm
