#include "Game/Actor/System/Action/actionSystemSetWindAction.h"

#include "KingSystem/World/worldManager.h"

namespace uking::action {

SystemSetWindAction::SystemSetWindAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool SystemSetWindAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SystemSetWindAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void SystemSetWindAction::leave_() {
    ksys::world::Manager::instance()->resetManualWind();
}

void SystemSetWindAction::loadParams_() {
    getDynamicParam(&mWindDirX_d, "WindDirX");
    getDynamicParam(&mWindDirY_d, "WindDirY");
    getDynamicParam(&mWindDirZ_d, "WindDirZ");
    getDynamicParam(&mWindPower_d, "WindPower");
    getDynamicParam(&mIsAutoWind_d, "IsAutoWind");
}

void SystemSetWindAction::calc_() {
    auto* mgr = ksys::world::Manager::instance();
    if (!mgr)
        return;

    const f32 power = *mWindPower_d;
    const f32 x = *mWindDirX_d;
    const f32 y = *mWindDirY_d;
    const f32 z = *mWindDirZ_d;
    mgr->setManualWind(false, sead::Vector3f(x, y, z), power);
}

}  // namespace uking::action
