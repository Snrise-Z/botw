#include "Game/Actor/Action/actionCalcVecLengthToGameData.h"

#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

CalcVecLengthToGameData::CalcVecLengthToGameData(const InitArg& arg) : ksys::act::ai::Action(arg) {}

CalcVecLengthToGameData::~CalcVecLengthToGameData() = default;

bool CalcVecLengthToGameData::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void CalcVecLengthToGameData::loadParams_() {
    getDynamicParam(&mCalcY_d, "CalcY");
    getDynamicParam(&mGameDataVec3fSrcName_d, "GameDataVec3fSrcName");
    getDynamicParam(&mGameDataFloatToName_d, "GameDataFloatToName");
}

bool CalcVecLengthToGameData::oneShot_() {
    auto* manager = ksys::gdt::Manager::instance();
    if (!manager) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return false;
    }

    sead::Vector3f vec = sead::Vector3f::zero;
    if (manager->getParam().get().getVec3f(&vec, mGameDataVec3fSrcName_d)) {
        // The Y component is only taken into account when CalcY is set.
        if (!mCalcY_d)
            vec.y = 0.0f;

        manager->setF32(vec.length(), mGameDataFloatToName_d);
    }

    return true;
}

}  // namespace uking::action
