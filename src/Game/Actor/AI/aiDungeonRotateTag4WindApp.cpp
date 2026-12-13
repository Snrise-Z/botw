#include "Game/Actor/AI/aiDungeonRotateTag4WindApp.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"

namespace uking::ai {

DungeonRotateTag4WindApp::DungeonRotateTag4WindApp(const InitArg& arg) : DungeonRotateTagApp(arg) {}

DungeonRotateTag4WindApp::~DungeonRotateTag4WindApp() = default;

bool DungeonRotateTag4WindApp::init_(sead::Heap* heap) {
    return DungeonRotateTagApp::init_(heap);
}

void DungeonRotateTag4WindApp::enter_(ksys::act::ai::InlineParamPack* params) {
    DungeonRotateTagApp::enter_(params);

    mPrevRotateCase = 0;
    mRotationRad = 0;
    mRotateCase = 0;

    const f32 tilt = *mTiltAngle_m;
    uking::ui::setDungeonRotationAngle(tilt * 0.017453292f, 0.0f, tilt * -0.017453292f);

    endRotation();
}

void DungeonRotateTag4WindApp::calc_() {
    DungeonRotateTagApp::calc_();
}

void DungeonRotateTag4WindApp::leave_() {
    DungeonRotateTagApp::leave_();
}

void DungeonRotateTag4WindApp::loadParams_() {
    DungeonRotateTagApp::loadParams_();
}

bool DungeonRotateTag4WindApp::isRotationEnabledMaybe() {
    return uking::ui::isUiStateIdActive(18);
}

bool DungeonRotateTag4WindApp::isRotateCase1() {
    return uking::ui::isDungeonRotationLeft();
}

bool DungeonRotateTag4WindApp::isRotateCase2() {
    return uking::ui::isDungeonRotationRight();
}

bool DungeonRotateTag4WindApp::isRotateCase3() {
    return uking::ui::isDungeonRotationHorizontal();
}

void DungeonRotateTag4WindApp::applyRotateCase1() {
    mRotateCase = 1;
    mRotationRad = *mTiltAngle_m;
}

void DungeonRotateTag4WindApp::applyRotateCase2() {
    mRotateCase = 2;
    mRotationRad = -*mTiltAngle_m;
}

void DungeonRotateTag4WindApp::applyRotateCase3() {
    mRotationRad = 0;
    mRotateCase = 0;
}

// NON_MATCHING: the compiler schedules the string pointer materialisation after the SafeString
// vtable store instead of before it; purely an instruction scheduling difference.
void DungeonRotateTag4WindApp::setRotationGdtFlags(int flag) {
    switch (flag) {
    case 0:
        ksys::gdt::setBoolByKey(true, "RemainsWind_RotHorizontal");
        ksys::gdt::setBoolByKey(false, "RemainsWind_Rotate");
        ksys::gdt::setBoolByKey(false, "RemainsWind_RotLeft");
        ksys::gdt::setBoolByKey(false, "RemainsWind_RotRight");
        break;
    case 1:
        ksys::gdt::setBoolByKey(true, "RemainsWind_RotLeft");
        ksys::gdt::setBoolByKey(false, "RemainsWind_Rotate");
        ksys::gdt::setBoolByKey(false, "RemainsWind_RotHorizontal");
        ksys::gdt::setBoolByKey(false, "RemainsWind_RotRight");
        break;
    case 2:
        ksys::gdt::setBoolByKey(true, "RemainsWind_RotRight");
        ksys::gdt::setBoolByKey(false, "RemainsWind_Rotate");
        ksys::gdt::setBoolByKey(false, "RemainsWind_RotHorizontal");
        ksys::gdt::setBoolByKey(false, "RemainsWind_RotLeft");
        break;
    case 3:
        ksys::gdt::setBoolByKey(true, "RemainsWind_Rotate");
        ksys::gdt::setBoolByKey(false, "RemainsWind_RotHorizontal");
        ksys::gdt::setBoolByKey(false, "RemainsWind_RotLeft");
        ksys::gdt::setBoolByKey(false, "RemainsWind_RotRight");
        break;
    }
}

void DungeonRotateTag4WindApp::endRotation() {
    mPrevRotateCase = mRotateCase;
    setRotationGdtFlags(mRotateCase);
    DungeonRotateTagApp::endRotation();
}

void DungeonRotateTag4WindApp::startRotation() {
    mPrevRotateCase = mRotateCase;
    setRotationGdtFlags(3);
    DungeonRotateTagApp::startRotation();
}

}  // namespace uking::ai
