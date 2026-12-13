#include "Game/Actor/AI/aiDungeonRotateTagApp.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

DungeonRotateTagApp::DungeonRotateTagApp(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DungeonRotateTagApp::~DungeonRotateTagApp() = default;

bool DungeonRotateTagApp::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonRotateTagApp::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void DungeonRotateTagApp::calc_() {
    auto* child = getCurrentChild();
    if (isRotationEnabledMaybe()) {
        if (isRotateCase1())
            applyRotateCase1();
        else if (isRotateCase2())
            applyRotateCase2();
        else if (isRotateCase3())
            applyRotateCase3();

        if (!isRotationDone())
            startRotation();
    } else {
        if (child->isFinished() || child->isFailed())
            endRotation();
    }
}

void DungeonRotateTagApp::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonRotateTagApp::loadParams_() {
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
}

bool DungeonRotateTagApp::isRotationDone() {
    return mPrevRotateCase == mRotateCase;
}

void DungeonRotateTagApp::endRotation() {
    changeChild("待機");
}

void DungeonRotateTagApp::startRotation() {
    ksys::act::ai::InlineParamPack pack;
    pack.addFloat(mRotationRad, "DynTargetAng", -1);
    changeChild("回転", &pack);
}

}  // namespace uking::ai
