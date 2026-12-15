#include "Game/ReplayableController.h"

#include <math/seadMathCalcCommon.h>

#include "Game/InputReplayRecorderMgrMaybe.h"
#include "Game/PadInputDevice.h"
#include "Game/ReplayFilePadInputDevice.h"
#include "Game/ReplayXmlWriter.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking {

ReplayableController::ReplayableController(const u32& port) : GameController(port) {}

ReplayableController::~ReplayableController() = default;

void ReplayableController::createDevices() {
    ReplayFilePadInputDevice* file_device = new (nullptr, 8) ReplayFilePadInputDevice();
    const sead::RuntimeTypeInfo::Interface* file_type_info =
        PadInputDevice::getRuntimeTypeInfoStatic();
    if (file_device)
        file_device->checkDerivedRuntimeTypeInfo(file_type_info);
    mReplayFileDevice.mDevice = file_device;
    InputReplayRecorderMgrMaybe::instance()->addDeviceIfAbsent(file_device);
    mReplayFileDevice.mFlags |= 1;
    file_device->initBitInputCallbackEntriesMaybe();

    ReplayXmlWriter* writer = new (nullptr, 8) ReplayXmlWriter();
    const sead::RuntimeTypeInfo::Interface* writer_type_info =
        PadInputDevice::getRuntimeTypeInfoStatic();
    if (writer)
        writer->checkDerivedRuntimeTypeInfo(writer_type_info);
    mReplayXmlWriter.mDevice = writer;
    InputReplayRecorderMgrMaybe::instance()->addDeviceIfAbsent(writer);
    mReplayXmlWriter.mFlags |= 1;
    constructPadBitInputCallbacks(writer);
    mPadInputDevice = writer;
}

// NON_MATCHING: identical logic and stores; the compiler hoists the ring buffer's fullness index
// computation above the pointer scaling, so the scaled pointer components are materialised in a
// different order (the original keeps the second component until the store). Codegen only:
// instruction scheduling and register allocation.
void ReplayableController::postCalcInput() {
    f32 result = 0;

    if (mPointerFlag.isOn(1)) {
        const sead::Vector2f pos(640.0f * mPointer.x, 360.0f * mPointer.y);

        if (mPointerPositions.size() >= mPointerPositions.capacity())
            mPointerPositions.remove(mPointerPositions.size() - 1);
        mPointerPositions.pushBackwards(pos);

        result = static_cast<f32>(detectPointerCircleGesture());
    }

    mPointerCircleGestureValue = result;

    if (mResetPointer & 1) {
        mPointer = sead::ControllerBase::cInvalidPointer;
        mPointerFlag.reset(1);
        mPadDetectState = 0;
        mPadState = 0;
    }

    if (ksys::gdt::getFlag_CameraRLReverse(false))
        mRightStick.x = -mRightStick.x;
    if (ksys::gdt::getFlag_CameraUpDownReverse(false))
        mRightStick.y = -mRightStick.y;
}

// NON_MATCHING: identical logic; the compiler walks the ring buffer index as a running offset
// (the original keeps a wrapped physical index) and orders the min/max selects and the bounds
// checks differently. Codegen only: strength reduction, instruction scheduling and register
// allocation.
int ReplayableController::detectPointerCircleGesture() {
    const s32 size = mPointerPositions.size();
    if (size < mPointerPositions.capacity())
        return 0;

    f32 min_x = sead::Mathf::maxNumber();
    f32 min_y = sead::Mathf::maxNumber();
    f32 max_x = sead::Mathf::minNumber();
    f32 max_y = sead::Mathf::minNumber();

    if (size != 0) {
        for (s32 i = 0; i < size; ++i) {
            const sead::Vector2f& pos = mPointerPositions[i];
            min_x = sead::Mathf::min(min_x, pos.x);
            min_y = sead::Mathf::min(min_y, pos.y);
            max_x = sead::Mathf::max(max_x, pos.x);
            max_y = sead::Mathf::max(max_y, pos.y);
        }
    }

    const f32 range_x = max_x - min_x;
    const f32 range_y = max_y - min_y;
    if (range_x <= 10.0f || range_y <= 10.0f)
        return 0;

    const f32 center_x = (min_x + max_x) * 0.5f;
    const f32 center_y = (min_y + max_y) * 0.5f;

    f32 total_angle = 0;
    s32 prev_dir = 0;
    bool valid = true;

    for (s32 i = 0; i < size - 1; ++i) {
        const sead::Vector2f& p0 = mPointerPositions[i];
        const sead::Vector2f& p1 = mPointerPositions[i + 1];
        const f32 x0 = p0.x - center_x;
        const f32 y0 = p0.y - center_y;
        const f32 x1 = p1.x - center_x;
        const f32 y1 = p1.y - center_y;

        const f32 angle = sead::Mathf::atan2(x0 * y1 - y0 * x1, x0 * x1 + y0 * y1);
        const f32 abs_angle = sead::Mathf::abs(angle);
        if (abs_angle <= 1e-5f || abs_angle >= 6.2831855f) {
            valid = false;
            continue;
        }

        const s32 dir = angle < 0.0f ? -1 : 1;
        if (prev_dir != 0 && prev_dir != dir)
            return 0;
        if (prev_dir == 0)
            prev_dir = dir;
        total_angle += angle;
    }

    if (!valid)
        return 0;
    if (sead::Mathf::abs(total_angle) >= 3.5f)
        return static_cast<int>(total_angle);
    return 0;
}

}  // namespace uking
