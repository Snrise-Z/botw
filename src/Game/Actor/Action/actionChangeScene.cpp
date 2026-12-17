#include "Game/Actor/Action/actionChangeScene.h"

#include "Game/Scene/gameScene.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

ChangeScene::ChangeScene(const InitArg& arg) : ChangeSceneBase(arg) {}

ChangeScene::~ChangeScene() {
    // The empty asm barrier stops the compiler from folding the destructor into a tail call to the
    // base destructor, keeping the vtable pointer store that the original destructor performs.
    asm("");
}

bool ChangeScene::init_(sead::Heap* heap) {
    return ChangeSceneBase::init_(heap);
}

void ChangeScene::enter_(ksys::act::ai::InlineParamPack* params) {
    ChangeSceneBase::enter_(params);

    if (isFinished() || isFailed())
        return;

    auto* evt_mgr = ksys::evt::Manager::instance();
    if (evt_mgr->getFlags() & 0x20) {
        setFinished();
        return;
    }

    if (evt_mgr->getFlags2() & 0x40) {
        resetGameSceneForChangeScene();
        return;
    }

    switch (*mFadeType_d) {
    case 0:
        gameSceneSetFadeType(0);
        break;
    case 1:
        gameSceneSetFadeType(1);
        break;
    case 2:
        gameSceneSetFadeType(2);
        break;
    }

    ChangeSceneBase::initWarpEventFlow(mWarpDestMapName_d, mWarpDestPosName_d);
    requestChangeScene(mWarpDestMapName_d, mWarpDestPosName_d, mStartType, false);
}

void ChangeScene::leave_() {
    ChangeSceneBase::leave_();
}

void ChangeScene::loadParams_() {
    ChangeSceneBase::loadParams_();
    getDynamicParam(&mFadeType_d, "FadeType");
    getDynamicParam(&mWarpDestMapName_d, "WarpDestMapName");
    getDynamicParam(&mWarpDestPosName_d, "WarpDestPosName");
}

void ChangeScene::calc_() {
    ChangeSceneBase::calc_();
}

}  // namespace uking::action
