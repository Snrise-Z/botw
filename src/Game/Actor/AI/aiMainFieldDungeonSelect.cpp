#include "Game/Actor/AI/aiMainFieldDungeonSelect.h"

#include "Game/Scene/gameStageInfo.h"

namespace uking::ai {

MainFieldDungeonSelect::MainFieldDungeonSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MainFieldDungeonSelect::~MainFieldDungeonSelect() = default;

bool MainFieldDungeonSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void MainFieldDungeonSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::SafeString map_name = uking::StageInfo::getCurrentMapName();
    if (map_name.findIndex("RemainsWind") != -1)
        changeChild("風の遺物", nullptr);
    else if (map_name.findIndex("RemainsElectric") != -1)
        changeChild("電気の遺物", nullptr);
    else if (map_name.findIndex("RemainsWater") != -1)
        changeChild("水の遺物", nullptr);
    else if (map_name.findIndex("RemainsFire") != -1)
        changeChild("火の遺物", nullptr);
    else if (map_name.findIndex("FinalTrial") != -1)
        changeChild("その他", nullptr);
    else
        changeChild("風の遺物", nullptr);
}

void MainFieldDungeonSelect::calc_() {}

void MainFieldDungeonSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MainFieldDungeonSelect::loadParams_() {}

}  // namespace uking::ai
