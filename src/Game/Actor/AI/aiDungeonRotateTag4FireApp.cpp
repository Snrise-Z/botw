#include "Game/Actor/AI/aiDungeonRotateTag4FireApp.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::ai {

DungeonRotateTag4FireApp::DungeonRotateTag4FireApp(const InitArg& arg) : DungeonRotateTagApp(arg) {}

DungeonRotateTag4FireApp::~DungeonRotateTag4FireApp() = default;

bool DungeonRotateTag4FireApp::init_(sead::Heap* heap) {
    return DungeonRotateTagApp::init_(heap);
}

void DungeonRotateTag4FireApp::enter_(ksys::act::ai::InlineParamPack* params) {
    DungeonRotateTagApp::enter_(params);

    mPrevRotateCase = 0;
    mRotationRad = 0;
    mRotateCase = 0;

    uking::ui::setDungeonRotationAngle(*mTiltAngle_m * 0.017453292f, 0.0f);

    endRotation();
}

void DungeonRotateTag4FireApp::calc_() {
    DungeonRotateTagApp::calc_();
}

void DungeonRotateTag4FireApp::leave_() {
    DungeonRotateTagApp::leave_();
}

void DungeonRotateTag4FireApp::loadParams_() {
    DungeonRotateTagApp::loadParams_();
}

bool DungeonRotateTag4FireApp::isRotationEnabledMaybe() {
    return uking::ui::isUiStateIdActive(19);
}

bool DungeonRotateTag4FireApp::isRotateCase1() {
    return uking::ui::isDungeonRotationTo90();
}

bool DungeonRotateTag4FireApp::isRotateCase2() {
    return uking::ui::isDungeonRotationTo0();
}

bool DungeonRotateTag4FireApp::isRotateCase3() {
    return false;
}

void DungeonRotateTag4FireApp::applyRotateCase1() {
    mRotateCase = 2;
    mRotationRad = *mTiltAngle_m;
}

void DungeonRotateTag4FireApp::applyRotateCase2() {
    mRotationRad = 0;
    mRotateCase = 0;
}

void DungeonRotateTag4FireApp::applyRotateCase3() {}

void DungeonRotateTag4FireApp::setRotationGdtFlags(int flag) {
    switch (flag) {
    case 0:
        ksys::gdt::setFlag_RemainsFire_Rotate0(true);
        ksys::gdt::setFlag_RemainsFire_RotateTo90(false);
        ksys::gdt::setFlag_RemainsFire_Rotate90(false);
        ksys::gdt::setFlag_RemainsFire_RotateTo0(false);
        break;
    case 1:
        ksys::gdt::setFlag_RemainsFire_RotateTo90(true);
        ksys::gdt::setFlag_RemainsFire_Rotate0(false);
        ksys::gdt::setFlag_RemainsFire_Rotate90(false);
        ksys::gdt::setFlag_RemainsFire_RotateTo0(false);
        break;
    case 2:
        ksys::gdt::setFlag_RemainsFire_Rotate90(true);
        ksys::gdt::setFlag_RemainsFire_Rotate0(false);
        ksys::gdt::setFlag_RemainsFire_RotateTo90(false);
        ksys::gdt::setFlag_RemainsFire_RotateTo0(false);
        break;
    case 3:
        ksys::gdt::setFlag_RemainsFire_RotateTo0(true);
        ksys::gdt::setFlag_RemainsFire_Rotate0(false);
        ksys::gdt::setFlag_RemainsFire_RotateTo90(false);
        ksys::gdt::setFlag_RemainsFire_Rotate90(false);
        break;
    }
}

void DungeonRotateTag4FireApp::endRotation() {
    mPrevRotateCase = mRotateCase;
    setRotationGdtFlags(mRotateCase);
    changeChild("待機");
}

void DungeonRotateTag4FireApp::startRotation() {
    mPrevRotateCase = mRotateCase;

    s32 flag;
    if (mRotateCase == 0)
        flag = 3;
    else if (mRotateCase == 2)
        flag = 1;
    else
        flag = mRotateCase;
    setRotationGdtFlags(flag);

    DungeonRotateTagApp::startRotation();
}

}  // namespace uking::ai
