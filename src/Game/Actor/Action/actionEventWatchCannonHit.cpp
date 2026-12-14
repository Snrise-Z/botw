#include "Game/Actor/Action/actionEventWatchCannonHit.h"

#include <math/seadMathCalcCommon.hpp>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

EventWatchCannonHit::EventWatchCannonHit(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventWatchCannonHit::~EventWatchCannonHit() = default;

bool EventWatchCannonHit::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventWatchCannonHit::enter_(ksys::act::ai::InlineParamPack* params) {
    mWatchFrameCount = 0.0f;
}

void EventWatchCannonHit::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventWatchCannonHit::loadParams_() {
    getDynamicParam(&mWatchFrame_d, "WatchFrame");
    getDynamicParam(&mXLinkKey_d, "XLinkKey");
}

void EventWatchCannonHit::calc_() {
    const f32* frame = mWatchFrame_d;
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    const bool reached = sead::Mathf::chase(&mWatchFrameCount, *frame, delta);

    auto* damage_mgr = mActor->getDamageMgr();
    if (damage_mgr && damage_mgr->getReactionType() == 4 &&
        static_cast<s32>(damage_mgr->getDamage()) >= 1) {
        if (!mXLinkKey_d.isEmpty())
            ksys::xlink::xlinkSearchAndEmit(mActor, mXLinkKey_d.cstr(),
                                            ksys::xlink::SearchType::Both, nullptr);
        setFinished();
        return;
    }

    if (reached)
        setFailed();
}

}  // namespace uking::action
