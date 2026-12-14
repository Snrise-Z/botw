#include "Game/Actor/Action/actionWarpPlayerToActor.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

WarpPlayerToActor::WarpPlayerToActor(const InitArg& arg) : DestPlayerWarpBase(arg) {}

WarpPlayerToActor::~WarpPlayerToActor() {
    // The explicit member destructor calls keep the generated destructor identical to the
    // original; the SafeString destructors are trivial, so this is equivalent to the implicit
    // calls.
    mActorName_d.~SafeStringBase();
    mGameDataVec3fRotDir_d.~SafeStringBase();
}

bool WarpPlayerToActor::init_(sead::Heap* heap) {
    return DestPlayerWarpBase::init_(heap);
}

void WarpPlayerToActor::enter_(ksys::act::ai::InlineParamPack* params) {
    DestPlayerWarpBase::enter_(params);
}

void WarpPlayerToActor::leave_() {
    DestPlayerWarpBase::leave_();
}

void WarpPlayerToActor::loadParams_() {
    DestPlayerWarpBase::loadParams_();
    getDynamicParam(&mDestinationX_d, "DestinationX");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDirectionY_d, "DirectionY");
    getDynamicParam(&mRotToVec3f_d, "RotToVec3f");
    getDynamicParam(&mRelativeDist_d, "RelativeDist");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mOnGround_d, "OnGround");
    getDynamicParam(&mGameDataVec3fRotDir_d, "GameDataVec3fRotDir");
    getDynamicParam(&mIsOffsetBaseTargetActor_d, "IsOffsetBaseTargetActor");
}

void WarpPlayerToActor::calc_() {
    DestPlayerWarpBase::calc_();
}

// NON_MATCHING: the found actor's position is kept in callee-saved registers instead of being
// spilled to the stack, which changes the frame layout, and the inlined scale/rotation matrix
// product is vectorised and scheduled differently (the diagonal scale multiply is folded). The
// computed destination matrix is identical. Codegen only.
void WarpPlayerToActor::calcWarpDestMtx() {
    // Locate the actor the player is warped to; its last matching instance is used.
    ksys::act::Actor* target = nullptr;
    sead::Vector3f target_pos = sead::Vector3f::zero;
    {
        auto* proc_mgr = ksys::act::BaseProcMgr::instance();
        sead::CriticalSection* cs = proc_mgr->lockProcMap();
        const auto filters = ksys::act::BaseProcMgr::ProcFilter::Sleeping |
                             ksys::act::BaseProcMgr::ProcFilter::Initializing |
                             ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck;
        for (auto* proc = proc_mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
             proc = proc_mgr->getNextProc(cs, proc, filters)) {
            auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
            if (!actor)
                continue;
            if (mActorName_d != actor->getName())
                continue;

            target = actor;
            target_pos = actor->getMtx().getTranslation();
        }
        proc_mgr->unlockProcMap();
    }

    sead::Vector3f dest;
    dest.x = *mDestinationX_d;
    dest.y = *mDestinationY_d;
    dest.z = *mDestinationZ_d;

    // Rotation coming from the game data direction; identity when it is not used.
    sead::Matrix34f rot = sead::Matrix34f::ident;
    if (!*mRotToVec3f_d) {
        // The destination may be expressed in the target actor's local space.
        if (target && *mIsOffsetBaseTargetActor_d)
            dest.rotate(target->getMtx());
    } else {
        auto* gdm = ksys::gdt::Manager::instance();
        if (!gdm) {
            setFailed();
            mFlags.set(Flag::Changeable);
            return;
        }

        sead::Vector3f dir = sead::Vector3f::zero;
        if (gdm->getParam().get().getVec3f(&dir, mGameDataVec3fRotDir_d)) {
            dir.y = 0.0f;
            dir.normalize();
            sead::Quatf q;
            if (q.makeVectorRotation(sead::Vector3f::ez, dir))
                rot.fromQuat(q);
        }
    }

    sead::Matrix34f mtx;
    mtx.makeS(mPlayerScale);
    mtx.setTranslation(dest);

    sead::Vector3f euler = sead::Vector3f::zero;
    euler.y = sead::Mathf::deg2rad(*mDirectionY_d);
    sead::Matrix34f yaw;
    yaw.makeR(euler);
    mtx.setMul(mtx, yaw);
    mtx.setMul(rot, mtx);

    sead::Vector3f pos = mtx.getTranslation() + target_pos;
    if (sead::Mathf::abs(*mRelativeDist_d) > sead::Mathf::epsilon() || *mOnGround_d) {
        if (sead::Mathf::abs(*mRelativeDist_d) > sead::Mathf::epsilon()) {
            sead::Vector3f dir = pos - uking::act::getPlayerPosition();
            dir.y = 0.0f;
            dir.normalize();
            pos -= dir * *mRelativeDist_d;
        }
        if (*mOnGround_d)
            uking::act::raycastBgAlongDirMaybe(100.0f, &pos, pos, -sead::Vector3f::ez);
    }
    mtx.setTranslation(pos);

    mWarpDestMtx = mtx;
}

}  // namespace uking::action
