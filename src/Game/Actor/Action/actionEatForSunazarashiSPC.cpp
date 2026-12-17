#include "Game/Actor/Action/actionEatForSunazarashiSPC.h"

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"

namespace uking::action {

EatForSunazarashiSPC::EatForSunazarashiSPC(const InitArg& arg) : HorseEatAction(arg) {}

EatForSunazarashiSPC::~EatForSunazarashiSPC() = default;

bool EatForSunazarashiSPC::init_(sead::Heap* heap) {
    return HorseEatAction::init_(heap);
}

void EatForSunazarashiSPC::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseEatAction::enter_(params);

    auto* target = mTargetActor_d;
    if (!target || !mPrevEatActorName_a)
        return;

    if (!target->hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(target, &accessor))
        return;

    // Remember which actor was eaten from so that leave_() can fire the matching event.
    static_cast<sead::BufferedSafeString*>(mPrevEatActorName_a)->copy(accessor.getName());
}

// NON_MATCHING: our build folds the constant bit flag mask into a direct bit test, where the
// original builds it with a variable shift and keeps the flag index in a stack temporary.
// Codegen only; the same flag bit is tested and the same event is fired.
void EatForSunazarashiSPC::leave_() {
    HorseEatAction::leave_();

    if (!mPrevEatActorName_a)
        return;

    if (isFinished() && mFlags.isOnBit(1) && mActor->checkBasicSig()) {
        if (auto* evt_mgr = ksys::evt::Manager::instance()) {
            ksys::evt::Metadata metadata("Animal_SunazarashiSP_C", "EatEnd");

            ksys::evt::CallArg arg;
            arg.mIsSkipStartInterval = false;
            arg.mMetadata = &metadata;
            arg.mUserData = nullptr;
            arg.mIsAsync = true;
            arg.mIsDemoEvent = true;
            arg.mActor = mActor;

            evt_mgr->callEvent(&arg);
        }
    } else {
        static_cast<sead::BufferedSafeString*>(mPrevEatActorName_a)->clear();
    }
}

void EatForSunazarashiSPC::loadParams_() {
    HorseEatAction::loadParams_();
    getAITreeVariable(&mPrevEatActorName_a, "PrevEatActorName");
}

void EatForSunazarashiSPC::calc_() {
    HorseEatAction::calc_();
}

}  // namespace uking::action
