#include "Game/Actor/Action/actionActorInfoToGameDataInt.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

ActorInfoToGameDataInt::ActorInfoToGameDataInt(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ActorInfoToGameDataInt::~ActorInfoToGameDataInt() = default;

bool ActorInfoToGameDataInt::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ActorInfoToGameDataInt::oneShot_() {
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

        s32 value = 0;
        if (mParameterName_d.findIndex("Life") != -1) {
            s32* life = actor->getLife();
            value = life ? *life : 1;
        }

        gdm->setS32(value, mGameDataIntToName_d);
    }
    mgr->unlockProcMap();

    return true;
}

void ActorInfoToGameDataInt::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mGameDataIntToName_d, "GameDataIntToName");
    getDynamicParam(&mParameterName_d, "ParameterName");
}

}  // namespace uking::action
