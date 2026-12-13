#include "KingSystem/System/GameController.h"

#include "Game/PadInputDevice.h"
#include "KingSystem/System/ControllerEnableMgr.h"

namespace uking {

// NON_MATCHING: the zero port passed to the base constructor is materialised with a 32-bit move
// instead of a 64-bit one.
GameController::GameController(s64 port) : SeadController(0), mPort(static_cast<s32>(port)) {}

GameController::~GameController() = default;

sead::SafeString GameController::getName() const {
    return sead::SafeString::cEmptyString;
}

void GameController::calcInput() {
    if (PadInputDevice* device = mPadInputDevice) {
        device->sampleInputsFromCallbacks();
        mPadHold.set(device->getHoldMask());

        if (device->isPointerCallbackBound()) {
            const PadInputDevice::PointerState* state = device->getPointerState();
            mPointer.x = state->mPos.x;
            mPointer.y = state->mPos.y;
            setPointerWithBound_(device->getPointerState()->mIsOn,
                                 device->getPointerState()->mTouchKeyHold,
                                 device->getPointerState()->mPos);
        }

        if (device->isStickCallbackBound()) {
            if (device->getStickValues().mSticks[0].length() > mLeftStick.length())
                mLeftStick = device->getStickValues().mSticks[0];
            if (device->getStickValues().mSticks[1].length() > mLeftStick.length())
                mRightStick = device->getStickValues().mSticks[1];
        }

        mLeftAnalogTrigger = 0;
        mRightAnalogTrigger = 0;
    }

    postCalcInput();
}

void GameController::postCalcInput() {}

// NON_MATCHING: codegen only: the false result on the null-instance path is materialised with an
// extra move instead of falling through.
bool GameController::isEnabled() const {
    if (ControllerEnableMgr* mgr = ControllerEnableMgr::instance())
        return mgr->isEnabled(mPort);
    return false;
}

}  // namespace uking
