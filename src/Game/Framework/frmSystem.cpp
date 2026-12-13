#include "Game/Framework/frmSystem.h"

#include <basis/seadNew.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>

#include "Game/Save/SaveSystem.h"
#include "Game/Scene/gameScene.h"
#include "KingSystem/Framework/frmController.h"
#include "KingSystem/Utils/HeapUtil.h"

// The name comes from the function list; the original function has an empty body.
extern "C" void nullsub_4162();

namespace uking::act {

void setMotionSensorOrientation(void* orientation);

}  // namespace uking::act

namespace uking::frm {

System::System() {
    act::setMotionSensorOrientation(&mMotionSensor.mMotionMtx);
}

System::~System() {}

bool System::init(const InitArg& arg) {
    mHeap = sead::ExpHeap::create(0, "uking::frm::System", arg.heap, 8,
                                  sead::Heap::cHeapDirection_Forward, true);
    GameScene::InitArg scene_arg{mHeap, arg.framework};
    mGameScene = new (mHeap, 8) GameScene;
    if (!mGameScene->initialize(scene_arg))
        return false;

    nullsub_4162();
    ksys::frm::Controller::instance()->setInputFlag(0, true);
    MotionSensor::setInstance(&mMotionSensor);
    ksys::util::adjustHeapOrCurrentHeap(mHeap);
    return true;
}

bool System::isReady() const {
    if (mGameScene)
        return uking::areGameBootupResourcesReady(mGameScene);
    return true;
}

void System::finalizeBootup() {
    if (mGameScene)
        uking::finalizeGameBootup(mGameScene);
}

void System::preCalc(sead::Framework*& framework) {
    auto fw = framework;
    mGameScene->preCalc(fw);
}

void System::calcAndRunStateMachine(sead::Framework*& framework) {
    mMotionSensor.calcController();
    uking::SaveSystem::instance()->calc();
    auto fw = framework;
    mGameScene->calcAndRunStateMachine(fw);
}

void System::postCalc(sead::Framework*& framework) {
    auto fw = framework;
    mGameScene->postCalc(fw);
}

}  // namespace uking::frm
