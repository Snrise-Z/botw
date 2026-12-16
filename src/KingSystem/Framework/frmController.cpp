#include "KingSystem/Framework/frmController.h"

#include <container/seadPtrArray.h>
#include <controller/nin/seadNinJoyNpadDevice.h>
#include <controller/seadControllerMgr.h>
#include <heap/seadHeapMgr.h>
#include <mc/seadCoreInfo.h>
#include <nn/hid.h>
#include <prim/seadScopedLock.h>

#include "KingSystem/Framework/frmControllerRumbleAddon.h"
#include "KingSystem/Framework/frmRumbleAddon.h"
#include "KingSystem/Framework/frmRumbleThread.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadNinJoyNpadController.h"
#include "KingSystem/Utils/seadNinSixAxisSensorAddon.h"

namespace ksys::frm {

// Global frame count used by the original implementation to compute the rumble thread duration.
extern s64 gFrameCount;

// Unnamed no-op helpers that the original implementation calls before allocating the heap object
// owned by the controller.
extern "C" void nullsub_4748();
extern "C" void nullsub_4749();

namespace {

// The pinned sead submodule does not expose sead::Controller::addAddon() or
// sead::ControllerMgr::addController(). Access the corresponding members by offset instead.
constexpr u32 cControllerAddonListOffset = 0x148;
constexpr u32 cControllerMgrControllersOffset = 0x188;

void addAddon(sead::Controller* controller, sead::ControllerAddon* addon) {
    auto* addons = reinterpret_cast<sead::OffsetList<sead::ControllerAddon>*>(
        reinterpret_cast<uintptr_t>(controller) + cControllerAddonListOffset);
    addons->pushBack(addon);
}

void addController(sead::ControllerMgr* mgr, sead::Controller* controller) {
    auto* controllers = reinterpret_cast<sead::PtrArray<sead::Controller>*>(
        reinterpret_cast<uintptr_t>(mgr) + cControllerMgrControllersOffset);
    controllers->pushBack(controller);
}

}  // namespace

Controller::~Controller() {
    mSeadControllers.clear();

    delete _28;
    _28 = nullptr;
}

u32 Controller::getState() const {
    return mInput.getState();
}

// NON_MATCHING: the cached frame count is converted to float once and kept live across the calls,
// while the original recomputes the conversion at each use.
bool Controller::init(const InitArg& arg, sead::Heap* heap) {
    mSeadControllers.initOffset(SeadController::getListNodeOffset());

    auto* mgr = sead::ControllerMgr::instance();
    mgr->pauseCalc(true);

    mRumbleThread = new (heap) RumbleThread(heap);

    const s64 frameCount = gFrameCount;

    mRumbleThread->mDuration = static_cast<s64>(static_cast<f32>(frameCount) * (1.0f / 30.0f));
    mRumbleThread->setAffinity(sead::CoreIdMask(sead::CoreId::cSub1));

    auto* controller = new (heap) sead::NinJoyNpadController(mgr, 0);
    addAddon(controller, new (heap) sead::NinSixAxisSensorAddon(controller, true));
    addAddon(controller, new (heap) sead::NinSixAxisSensorAddon(controller, false));
    auto* rumble_addon = new (heap) ControllerRumbleAddon(controller, 0);
    addAddon(controller, new (heap) RumbleAddon(rumble_addon, mRumbleThread));
    addController(mgr, controller);

    controller = new (heap) sead::NinJoyNpadController(mgr, 8);
    addAddon(controller, new (heap) sead::NinSixAxisSensorAddon(controller, true));
    rumble_addon = new (heap) ControllerRumbleAddon(controller, 0);
    addAddon(controller, new (heap) RumbleAddon(rumble_addon, mRumbleThread));
    addController(mgr, controller);

    auto* device = mgr->getControlDeviceAs<sead::NinJoyNpadDevice*>();
    device->setSupportedNpadStyleSet(nn::hid::NpadStyleSet{{7}});
    device->setNpadJoyHoldType(nn::hid::NpadJoyHoldType(1));
    device->setNpadIdUpdateNum(2);
    device->setNpadJoyAssignmentModeDual(0);
    device->setNpadJoyAssignmentModeDual(1);

    mRumbleThread->mDuration = static_cast<s64>(static_cast<f32>(frameCount) * (1.0f / 120.0f));
    mRumbleThread->start();

    {
        sead::ScopedCurrentHeapSetter heap_setter(heap);
        nullsub_4748();
        nullsub_4749();
        _28 = new (heap) Listener;
    }

    InitArg local;
    return mInput.initialize(local);
}

// NON_MATCHING: the temporary boolean passed to Input::calc is placed in a different stack slot.
void Controller::calc() {
    calc_();

    sead::ControllerMgr::instance()->calc();

    bool flag = true;
    mInput.calc(flag);
    mInputFlags.update();

    mCS.lock();
    for (auto& controller : mSeadControllers)
        controller.clearUpdateFlag_();
    mCS.unlock();

    _30 = 1;
}

void Controller::setInputFlag(s64 value, bool enabled) {
    mInputFlags.setFlag(static_cast<u32>(value), enabled);
}

Controller::Input& Controller::getInput() {
    return mInput;
}

sead::Controller* Controller::getSeadController() const {
    return nullptr;
}

bool Controller::isInputFlagSet(s64 value) const {
    return mInputFlags.isFlagSet(static_cast<u32>(value));
}

void Controller::addSeadController(SeadController* controller) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);
    mSeadControllers.pushBack(controller);
}

void Controller::removeSeadController(SeadController* controller) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);
    mSeadControllers.erase(controller);
}

Controller::Listener::~Listener() {}

}  // namespace ksys::frm
