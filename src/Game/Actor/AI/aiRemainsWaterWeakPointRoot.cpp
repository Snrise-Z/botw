#include "Game/Actor/AI/aiRemainsWaterWeakPointRoot.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::ai {

RemainsWaterWeakPointRoot::RemainsWaterWeakPointRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RemainsWaterWeakPointRoot::~RemainsWaterWeakPointRoot() = default;

bool RemainsWaterWeakPointRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RemainsWaterWeakPointRoot::enter_(ksys::act::ai::InlineParamPack*) {
    uking::act::setTgIgnoreObstacle(mActor, true);

    if (ksys::gdt::getFlag_Water_Relic_Step4(false)) {
        changeChild("戦闘終了");
        return;
    }

    if (mActor->checkLinkBasicSig()) {
        changeChild("機能停止");
        return;
    }

    const bool is_battle_time = ksys::gdt::getFlag_Water_Relic_BattleTime(false);
    mActor->emitBasicSigOff();
    if (is_battle_time)
        changeChild("起動中");
    else
        changeChild("待機");
}

void RemainsWaterWeakPointRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RemainsWaterWeakPointRoot::loadParams_() {}

}  // namespace uking::ai
