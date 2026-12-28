#include "Game/Actor/Action/actionWarpToActor.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Action/actionWarpTransform.h"
#include "Game/Actor/NPC/actNpc.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

WarpToActor::WarpToActor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WarpToActor::~WarpToActor() = default;

bool WarpToActor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WarpToActor::loadParams_() {
    getDynamicParam(&mDestinationX_d, "DestinationX");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDirectionY_d, "DirectionY");
    getDynamicParam(&mRotToVec3f_d, "RotToVec3f");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mGameDataVec3fRotDir_d, "GameDataVec3fRotDir");
}

bool WarpToActor::oneShot_() {
    if (!mActor)
        return false;

    mScale.set(mActor->getScale());
    calcWarpMatrix();
    // A missing game data manager marks the action as failed but leaves the last matrix in use.
    mActor->setMtx(mWarpMtx, false, true);

    if (auto* npc = sead::DynamicCast<act::NPC>(mActor)) {
        npc->mWarpDestY = mWarpMtx.getTranslation().y;
        npc->mFlags |= 2;
    }
    return true;
}

// NON_MATCHING: clang spills the target differently and swaps the dot product's X and Y terms.
void WarpToActor::calcWarpMatrix() {
    sead::Vector3f target = sead::Vector3f::zero;
    sead::Vector3f rotation = sead::Vector3f::zero;
    auto* proc_mgr = ksys::act::BaseProcMgr::instance();
    auto* cs = proc_mgr->lockProcMap();
    using Filter = ksys::act::BaseProcMgr::ProcFilter;
    const auto filters = Filter::Sleeping | Filter::Initializing | Filter::SkipAccessCheck;
    // Use the last match, copying its position while the proc map is locked.
    for (auto* proc = proc_mgr->getNextProc(cs, nullptr, filters); proc;
         proc = proc_mgr->getNextProc(cs, proc, filters)) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
        if (actor && mActorName_d == actor->getName())
            actor->getMtx().getTranslation(target);
    }
    proc_mgr->unlockProcMap();

    const sead::Vector3f offset(*mDestinationX_d, *mDestinationY_d, *mDestinationZ_d);
    rotation.y = sead::Mathf::deg2rad(*mDirectionY_d);
    sead::Matrix34f direction;
    direction.makeIdentity();
    if (*mRotToVec3f_d) {
        auto* mgr = ksys::gdt::Manager::instance();
        if (!mgr) {
            setFailed();
            mFlags.set(Flag::Changeable);
            return;
        }

        sead::Vector3f dir = sead::Vector3f::zero;
        if (mgr->getParam().get().getVec3f(&dir, mGameDataVec3fRotDir_d))
            applyWarpDirection(direction, dir);
    }
    makeWarpTransform(mWarpMtx, mScale, rotation, offset, direction, target);
}

}  // namespace uking::action
