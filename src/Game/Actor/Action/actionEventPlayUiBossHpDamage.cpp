#include "Game/Actor/Action/actionEventPlayUiBossHpDamage.h"

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

EventPlayUiBossHpDamage::EventPlayUiBossHpDamage(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventPlayUiBossHpDamage::~EventPlayUiBossHpDamage() = default;

bool EventPlayUiBossHpDamage::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventPlayUiBossHpDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    f32 rate = 0.0f;
    if (ksys::gdt::getFlag_Clear_RemainsWind())
        rate += 1.0f;
    if (ksys::gdt::getFlag_Clear_RemainsWater())
        rate += 1.0f;
    if (ksys::gdt::getFlag_Clear_RemainsFire())
        rate += 1.0f;
    if (ksys::gdt::getFlag_Clear_RemainsElectric())
        rate += 1.0f;

    ksys::gdt::setFlag_DispBossGaugeRate_Demo(rate * -0.125f + 1.0f);
}

void EventPlayUiBossHpDamage::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventPlayUiBossHpDamage::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
}

void EventPlayUiBossHpDamage::calc_() {
    setFinished();
}

}  // namespace uking::action
