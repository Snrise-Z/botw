#include "Game/Actor/Action/actionActorInfoToGameDataVec3.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

ActorInfoToGameDataVec3::ActorInfoToGameDataVec3(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ActorInfoToGameDataVec3::~ActorInfoToGameDataVec3() = default;

bool ActorInfoToGameDataVec3::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ActorInfoToGameDataVec3::oneShot_() {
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

        sead::Vector3f value = sead::Vector3f::zero;
        if (mUniqueName_d.isEmpty() || mUniqueName_d == "NoUniqueName") {
            if (mParameterName_d.findIndex("Pos") != -1)
                value = actor->getMtx().getTranslation();
            else if (mParameterName_d.findIndex("Vel") != -1)
                value = actor->getVelocity();

            gdm->setVec3f(value, mGameDataVec3fToName_d);
        } else {
            const char* unique_name = actor->getUniqueName();
            if (unique_name == nullptr) {
                if (mParameterName_d.findIndex("Pos") != -1)
                    value = actor->getMtx().getTranslation();
                else if (mParameterName_d.findIndex("Vel") != -1)
                    value = actor->getVelocity();

                gdm->setVec3f(value, mGameDataVec3fToName_d);
            } else if (mUniqueName_d == actor->getUniqueName()) {
                if (mParameterName_d.findIndex("Pos") != -1)
                    value = actor->getMtx().getTranslation();
                else if (mParameterName_d.findIndex("Vel") != -1)
                    value = actor->getVelocity();

                gdm->setVec3f(value, mGameDataVec3fToName_d);
            }
        }
    }
    mgr->unlockProcMap();

    return true;
}

void ActorInfoToGameDataVec3::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mGameDataVec3fToName_d, "GameDataVec3fToName");
    getDynamicParam(&mParameterName_d, "ParameterName");
}

}  // namespace uking::action
