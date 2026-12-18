#include "Game/Actor/Action/actionActorInfoToGameDataFloat.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

ActorInfoToGameDataFloat::ActorInfoToGameDataFloat(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ActorInfoToGameDataFloat::~ActorInfoToGameDataFloat() = default;

bool ActorInfoToGameDataFloat::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ActorInfoToGameDataFloat::oneShot_() {
    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return false;
    }

    auto* mgr = ksys::act::BaseProcMgr::instance();
    sead::CriticalSection* cs = mgr->lockProcMap();
    const auto filters = ksys::act::BaseProcMgr::ProcFilter::Sleeping |
                         ksys::act::BaseProcMgr::ProcFilter::Initializing |
                         ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck;
    for (auto* proc = mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
         proc = mgr->getNextProc(cs, proc, filters)) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
        if (!actor)
            continue;

        if (mActorName_d != actor->getName())
            continue;

        f32 value = 0;
        if (mParameterName_d.findIndex("DepthInWater") != -1)
            value = actor->getDepthInWater();

        gdm->setF32(value, mGameDataFloatToName_d);
    }
    mgr->unlockProcMap();

    return true;
}

void ActorInfoToGameDataFloat::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mGameDataFloatToName_d, "GameDataFloatToName");
    getDynamicParam(&mParameterName_d, "ParameterName");
}

}  // namespace uking::action
