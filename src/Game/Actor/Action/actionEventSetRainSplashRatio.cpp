#include "Game/Actor/Action/actionEventSetRainSplashRatio.h"
#include "KingSystem/World/worldManager.h"

namespace uking::action {

EventSetRainSplashRatio::EventSetRainSplashRatio(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventSetRainSplashRatio::~EventSetRainSplashRatio() = default;

bool EventSetRainSplashRatio::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventSetRainSplashRatio::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void EventSetRainSplashRatio::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventSetRainSplashRatio::loadParams_() {
    getDynamicParam(&mRainSplashRatio_d, "RainSplashRatio");
}

void EventSetRainSplashRatio::calc_() {
    if (isFailed())
        return;

    auto* mgr = ksys::world::Manager::instance();
    if (!mgr) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    auto* weather = mgr->getWeatherMgr();
    weather->setRainSplashRatio(*mRainSplashRatio_d);
    setFinished();
}

}  // namespace uking::action
