#include "Game/Actor/Player/Action/actionPlayerWakeBoardReady.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerRagdollPhysics.h"
#include "Game/Actor/Player/actWakeBoardPhysics.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLimiter.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/actNearestActorSearch.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::action {

namespace {
// The sand seal actors that may pull the wake board.
constexpr const char* cSandSealActorName = "Animal_SunazarashiSP_A";
}  // namespace

PlayerWakeBoardReady::PlayerWakeBoardReady(const InitArg& arg) : PlayerAction(arg) {}

PlayerWakeBoardReady::~PlayerWakeBoardReady() = default;

bool PlayerWakeBoardReady::isChangeable() const {
    return false;
}

// NON_MATCHING: the operations and their order are identical; this build additionally reloads
// the actor pointer before the second of the two adjacent waterfall-climb-speed resets instead of
// reusing the register, which makes the function a few bytes larger. Codegen only.
void PlayerWakeBoardReady::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("WakeBoarding", true,
                                                                        -1.0f);

    if (!mActor->getConnectedCalcChild()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&static_cast<uking::act::Player*>(mActor)->mWakeBoardLink,
                                &accessor);
        accessor.setThisActorAsChild(mActor, false);
        static_cast<uking::act::Player*>(mActor)->mRagdoll->mWakeBoardPhysics->mRider = mActor;
    }

    static_cast<uking::act::Player*>(mActor)->mIsWakeBoardReady = acquireOrSpawnSandSeal();
    static_cast<uking::act::Player*>(mActor)->mIsWakeBoardStarted = false;
    static_cast<uking::act::Player*>(mActor)->mWaterFallClimbSpeed.value = 0.0f;
    static_cast<uking::act::Player*>(mActor)->mWaterFallClimbSpeed.prev_value = 0.0f;
}

void PlayerWakeBoardReady::leave_() {}

void PlayerWakeBoardReady::loadParams_() {
    getDynamicParam(&mCreateSelf_d, "CreateSelf");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

// NON_MATCHING: the operations, calls and their order are identical; only the stack frame layout
// (locals are addressed from the frame pointer instead of the stack pointer) and the register
// allocation differ. Codegen only.
bool PlayerWakeBoardReady::acquireOrSpawnSandSeal() {
    if (*mCreateSelf_d) {
        if (!mProcHandle.isAllocatedOrFailed()) {
            sead::Matrix34f mtx = static_cast<uking::act::Player*>(mActor)->getMtx();

            sead::Vector3f pos;
            pos.setRotated(mtx, sead::Vector3f(0.0f, 1.0f, 4.0f));
            pos += static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;

            ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
            ksys::phys::enableGroundLayersForRayCast(&query);
            query.setStartAndDisplacementScaled(pos, -sead::Vector3f::ey, 15.0f);
            if (query.worldRayCast(ksys::phys::ContactLayerType::Entity))
                query.getHitPosition(&pos);

            ksys::act::InstParamPack pack;
            pack->addMatrix(mtx);
            ksys::act::ActorCreator::instance()->requestCreateActor(
                cSandSealActorName, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
                &mProcHandle, &pack, nullptr, 1);
            return false;
        }

        if (mProcHandle.hasProcCreationFailed()) {
            mProcHandle.deleteProcIfFailed();
            return false;
        }

        if (mProcHandle.isProcReady()) {
            auto* proc = mProcHandle.releaseAndWakeProc();
            if (proc && sead::IsDerivedFrom<ksys::act::Actor>(proc)) {
                ksys::act::ActorLimiter::instance()
                    ->get(ksys::act::ActorLimiter::Category::SandSeal)
                    .addActor(proc, true);
                static_cast<uking::act::Player*>(mActor)->mSandSealLink.acquire(proc, false);

                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&static_cast<uking::act::Player*>(mActor)->mSandSealLink,
                                        &accessor);
                accessor.acquireConnectRopeBodyMaybe(
                    static_cast<uking::act::Player*>(mActor)->mRagdoll->mWakeBoardPhysics);
                static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x20000;
                static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 |= 0x10000;
                return true;
            }
        }

        return false;
    }

    auto* proc_mgr = ksys::act::BaseProcMgr::instance();
    if (!proc_mgr)
        return false;

    ksys::act::BaseProc* proc = nullptr;
    ksys::act::NearestActorSearch search(mUniqueName_d.cstr(), mActor, &proc, sead::Vector3f::zero);
    sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
        &search, &ksys::act::NearestActorSearch::search);
    proc_mgr->forEachProc(cSandSealActorName, delegate,
                          ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
    if (!proc)
        return false;

    static_cast<uking::act::Player*>(mActor)->mSandSealLink.acquire(proc, false);
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&static_cast<uking::act::Player*>(mActor)->mSandSealLink,
                                &accessor);
        accessor.acquireConnectRopeBodyMaybe(
            static_cast<uking::act::Player*>(mActor)->mRagdoll->mWakeBoardPhysics);

        const sead::Matrix34f& seal_mtx = accessor.getActorMtx();
        auto* player = static_cast<uking::act::Player*>(mActor);
        const u32 yaw_idx =
            sead::MathCalcCommon<f32>::atan2Idx(seal_mtx.m[0][3] - player->mWaterFallBasePos.x,
                                                seal_mtx.m[2][3] - player->mWaterFallBasePos.z);
        player->setFacingYawIdx(&yaw_idx);
        player->mStateFlags |= 0x20000;
        player->mPlayerFlags2 |= 0x10000;
    }
    return true;
}

void PlayerWakeBoardReady::calc_() {
    if (!static_cast<uking::act::Player*>(mActor)->mIsWakeBoardReady) {
        static_cast<uking::act::Player*>(mActor)->mIsWakeBoardReady = acquireOrSpawnSandSeal();
        return;
    }

    if (static_cast<uking::act::Player*>(mActor)->mIsWakeBoardStarted) {
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x800000;
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x20000;

        if (static_cast<uking::act::Player*>(mActor)->isShieldEquippedImpl()) {
            static_cast<uking::act::Player*>(mActor)->drawShield();
            static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 &= ~0x8;
        }

        if (auto* physics =
                static_cast<uking::act::Player*>(mActor)->getRagdollPhysics()->mWakeBoardPhysics) {
            if (!(physics->mFlags & 0x4))
                physics->mFlags |= 0x8;
            physics->calc(static_cast<uking::act::Player*>(mActor)->getASList(), false);
        }
    } else if (static_cast<uking::act::Player*>(mActor)->getConnectedCalcChild()) {
        if (auto* physics =
                static_cast<uking::act::Player*>(mActor)->getRagdollPhysics()->mWakeBoardPhysics) {
            if (!(physics->mFlags & 0x1))
                physics->start();
        }
        static_cast<uking::act::Player*>(mActor)->mIsWakeBoardStarted = true;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();
    setFinished();
}

}  // namespace uking::action
