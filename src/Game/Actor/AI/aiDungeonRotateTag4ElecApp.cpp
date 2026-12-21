#include "Game/Actor/AI/aiDungeonRotateTag4ElecApp.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"

namespace uking::ai {

DungeonRotateTag4ElecApp::DungeonRotateTag4ElecApp(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DungeonRotateTag4ElecApp::~DungeonRotateTag4ElecApp() = default;

bool DungeonRotateTag4ElecApp::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonRotateTag4ElecApp::enter_(ksys::act::ai::InlineParamPack* params) {
    mRotateState = 0;
    mTargetAngle = 0.0f;
    mPrevRotateState = 0;

    switch (*mCtrlDgnRemainsElectricBodyPart_m) {
    case 0:
        ksys::gdt::setBoolByKey(true, "RemainsElectric_Drum1Rotate0", false);
        break;
    case 1:
        ksys::gdt::setBoolByKey(true, "RemainsElectric_Drum2Rotate0", false);
        break;
    case 2:
        ksys::gdt::setBoolByKey(true, "RemainsElectric_Drum3Rotate0", false);
        break;
    }

    changeChild("待機");
}

void DungeonRotateTag4ElecApp::calc_() {
    auto* child = getCurrentChild();

    // The dungeon map state identifies the rotating parts with ids that start at 0x18, while the
    // map unit parameter holds the drum index (0, 1 or 2) instead.
    const s32 part = *mCtrlDgnRemainsElectricBodyPart_m;
    const s32 part_id = static_cast<u32>(part) < 3 ? part + 0x18 : -1;

    if (uking::ui::consumeDungeonRotateRequest(part_id)) {
        if (uking::ui::isDungeonRotateTarget0(part_id)) {
            mRotateState = 0;
            mTargetAngle = 0.0f;
        } else if (uking::ui::isDungeonRotateTarget3(part_id)) {
            mRotateState = 1;
            mTargetAngle = 90.0f;
        } else if (uking::ui::isDungeonRotateTarget2(part_id)) {
            mRotateState = 2;
            mTargetAngle = 180.0f;
        } else if (uking::ui::isDungeonRotateTarget1(part_id)) {
            mRotateState = 3;
            mTargetAngle = -90.0f;
        }

        if (mPrevRotateState != mRotateState)
            clearRotateFlagAndChangeToRotateChild();
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        mPrevRotateState = mRotateState;

        switch (*mCtrlDgnRemainsElectricBodyPart_m) {
        case 0:
            ksys::gdt::setBoolByKey(mRotateState == 0, "RemainsElectric_Drum1Rotate0", false);
            break;
        case 1:
            ksys::gdt::setBoolByKey(mRotateState == 0, "RemainsElectric_Drum2Rotate0", false);
            break;
        case 2:
            ksys::gdt::setBoolByKey(mRotateState == 0, "RemainsElectric_Drum3Rotate0", false);
            break;
        }

        changeChild("待機");
    }
}

void DungeonRotateTag4ElecApp::clearRotateFlagAndChangeToRotateChild() {
    mPrevRotateState = mRotateState;

    switch (*mCtrlDgnRemainsElectricBodyPart_m) {
    case 0:
        ksys::gdt::setBoolByKey(false, "RemainsElectric_Drum1Rotate0", false);
        break;
    case 1:
        ksys::gdt::setBoolByKey(false, "RemainsElectric_Drum2Rotate0", false);
        break;
    case 2:
        ksys::gdt::setBoolByKey(false, "RemainsElectric_Drum3Rotate0", false);
        break;
    }

    ksys::act::ai::InlineParamPack params;
    params.addFloat(mTargetAngle, "DynTargetAng", -1);
    changeChild("回転", &params);
}

void DungeonRotateTag4ElecApp::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonRotateTag4ElecApp::loadParams_() {
    getMapUnitParam(&mCtrlDgnRemainsElectricBodyPart_m, "CtrlDgnRemainsElectricBodyPart");
    getMapUnitParam(&mInitDgnRotRad_m, "InitDgnRotRad");
}

}  // namespace uking::ai
