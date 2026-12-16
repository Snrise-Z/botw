#include "Game/Actor/AI/aiDungeonRotateTag4WaterApp.h"

#include "Game/UI/uiUtils.h"

namespace uking::ai {

DungeonRotateTag4WaterApp::DungeonRotateTag4WaterApp(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DungeonRotateTag4WaterApp::~DungeonRotateTag4WaterApp() = default;

bool DungeonRotateTag4WaterApp::init_(sead::Heap* heap) {
    *mTargetRad_a = 0;
    *mTargetRadMax_a = 0;
    *mTargetRadMin_a = 0;
    return true;
}

// NON_MATCHING: the compiler keeps one more level pointer live across the two calls below and
// therefore spills one of them, materialising the first level's address earlier and reusing it at
// the switch; this is purely a register allocation difference.
void DungeonRotateTag4WaterApp::enter_(ksys::act::ai::InlineParamPack* params) {
    f32 levels[10];
    levels[0] = *mLv0_s;
    levels[1] = *mLv1_s;
    levels[2] = *mLv2_s;
    levels[3] = *mLv3_s;
    levels[4] = *mLv4_s;
    levels[5] = *mLv5_s;
    levels[6] = *mLv6_s;
    levels[7] = *mLv7_s;
    levels[8] = *mLv8_s;
    levels[9] = *mLv9_s;

    *mTargetRadMax_a = *mLv9_s;
    *mTargetRadMin_a = *mLv0_s;

    uking::ui::setDungeonRotationLevels(levels);

    const s32 state = uking::ui::getDungeonRotationState();
    switch (state) {
    case 0:
        *mTargetRad_a = *mLv0_s;
        break;
    case 1:
        *mTargetRad_a = *mLv1_s;
        break;
    case 2:
        *mTargetRad_a = *mLv2_s;
        break;
    case 3:
        *mTargetRad_a = *mLv3_s;
        break;
    case 4:
        *mTargetRad_a = *mLv4_s;
        break;
    case 5:
        *mTargetRad_a = *mLv5_s;
        break;
    case 6:
        *mTargetRad_a = *mLv6_s;
        break;
    case 7:
        *mTargetRad_a = *mLv7_s;
        break;
    case 8:
        *mTargetRad_a = *mLv8_s;
        break;
    case 9:
        *mTargetRad_a = *mLv9_s;
        break;
    default:
        *mTargetRad_a = 0;
        break;
    }
    mPrevRotationState = state;

    changeChild("待機");
}

void DungeonRotateTag4WaterApp::calc_() {
    auto* child = getCurrentChild();

    if (uking::ui::isUiStateIdActive(23) &&
        mPrevRotationState != uking::ui::getDungeonRotationState()) {
        const s32 state = uking::ui::getDungeonRotationState();
        switch (state) {
        case 0:
            *mTargetRad_a = *mLv0_s;
            break;
        case 1:
            *mTargetRad_a = *mLv1_s;
            break;
        case 2:
            *mTargetRad_a = *mLv2_s;
            break;
        case 3:
            *mTargetRad_a = *mLv3_s;
            break;
        case 4:
            *mTargetRad_a = *mLv4_s;
            break;
        case 5:
            *mTargetRad_a = *mLv5_s;
            break;
        case 6:
            *mTargetRad_a = *mLv6_s;
            break;
        case 7:
            *mTargetRad_a = *mLv7_s;
            break;
        case 8:
            *mTargetRad_a = *mLv8_s;
            break;
        case 9:
            *mTargetRad_a = *mLv9_s;
            break;
        default:
            *mTargetRad_a = 0;
            break;
        }
        mPrevRotationState = state;

        if (!isCurrentChild("回転"))
            changeChild("回転");
    } else {
        if (child->isFinished() || child->isFailed()) {
            if (isCurrentChild("回転"))
                changeChild("待機");
        }
    }
}

void DungeonRotateTag4WaterApp::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonRotateTag4WaterApp::loadParams_() {
    getStaticParam(&mLv0_s, "Lv0");
    getStaticParam(&mLv1_s, "Lv1");
    getStaticParam(&mLv2_s, "Lv2");
    getStaticParam(&mLv3_s, "Lv3");
    getStaticParam(&mLv4_s, "Lv4");
    getStaticParam(&mLv5_s, "Lv5");
    getStaticParam(&mLv6_s, "Lv6");
    getStaticParam(&mLv7_s, "Lv7");
    getStaticParam(&mLv8_s, "Lv8");
    getStaticParam(&mLv9_s, "Lv9");
    getAITreeVariable(&mTargetRad_a, "TargetRad");
    getAITreeVariable(&mTargetRadMax_a, "TargetRadMax");
    getAITreeVariable(&mTargetRadMin_a, "TargetRadMin");
}

}  // namespace uking::ai
