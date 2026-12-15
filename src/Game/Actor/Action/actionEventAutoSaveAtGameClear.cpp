#include "Game/Actor/Action/actionEventAutoSaveAtGameClear.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Save/SaveSystem.h"
#include "Game/gamePlayReport.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"

namespace uking::action {

EventAutoSaveAtGameClear::EventAutoSaveAtGameClear(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventAutoSaveAtGameClear::~EventAutoSaveAtGameClear() = default;

bool EventAutoSaveAtGameClear::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventAutoSaveAtGameClear::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setBoolByKey(true, mGameClearFlag_d, true);
    reportGanonQuestFinished();
    uking::act::removeFromInventoryIfEquipped(sead::SafeString("Weapon_Bow_071"));

    if (ksys::gdt::getFlag_IsTempAddBowPouch()) {
        ksys::gdt::setFlag_BowPorchStockNum(ksys::gdt::getFlag_BowPorchStockNum() - 1);
        ksys::gdt::setFlag_IsTempAddBowPouch(false);
    }

    if (auto* save_system = SaveSystem::instance())
        save_system->requestAutoSaveForGameClear(mGameClearFlag_d);
}

void EventAutoSaveAtGameClear::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventAutoSaveAtGameClear::loadParams_() {
    getDynamicParam(&mRestartYDegree_d, "RestartYDegree");
    getDynamicParam(&mGameClearFlag_d, "GameClearFlag");
    getDynamicParam(&mRestartPoint_d, "RestartPoint");
}

void EventAutoSaveAtGameClear::calc_() {
    if (auto* save_system = SaveSystem::instance()) {
        if (save_system->isFinishedSaving())
            setFinished();
    }
}

}  // namespace uking::action
