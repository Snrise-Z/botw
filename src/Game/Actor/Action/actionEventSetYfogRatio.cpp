#include "Game/Actor/Action/actionEventSetYfogRatio.h"
#include "KingSystem/World/worldManager.h"

namespace uking::action {

EventSetYfogRatio::EventSetYfogRatio(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventSetYfogRatio::~EventSetYfogRatio() = default;

bool EventSetYfogRatio::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventSetYfogRatio::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void EventSetYfogRatio::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventSetYfogRatio::loadParams_() {
    getDynamicParam(&mYfogRatio_d, "YfogRatio");
}

void EventSetYfogRatio::calc_() {
    if (isFailed())
        return;

    auto* mgr = ksys::world::Manager::instance();
    if (!mgr) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    auto* env = mgr->getEnvMgr();
    env->setYfogRatio(*mYfogRatio_d);
    setFinished();
}

}  // namespace uking::action
