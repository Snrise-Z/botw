#include "Game/Actor/Player/Action/actionDemoPlayerZoraRide.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

DemoPlayerZoraRide::DemoPlayerZoraRide(const InitArg& arg) : PlayerAction(arg) {}

DemoPlayerZoraRide::~DemoPlayerZoraRide() = default;

bool DemoPlayerZoraRide::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void DemoPlayerZoraRide::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    mIsSetUp = false;

    if (!ksys::gdt::Manager::instance()) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    auto* mgr = ksys::act::BaseProcMgr::instance();
    auto* cs = mgr->lockProcMap();
    const auto filters = ksys::act::BaseProcMgr::ProcFilter::Sleeping |
                         ksys::act::BaseProcMgr::ProcFilter::Initializing |
                         ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck;
    for (auto* proc = mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
         proc = mgr->getNextProc(cs, proc, filters)) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
        if (!actor)
            continue;

        if (proc->getName() != "Npc_Zora030")
            continue;

        // Acquire the Zora and make the player a child of it, then bind the player's model to
        // the Zora's saddle.
        ksys::act::BaseProcLink link;
        link.acquire(proc, false);

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        accessor.setThisActorAsParent(mActor, false);

        mModelBindInfo.getLink().acquire(proc, false);
        ksys::act::ActorBind& bind = mModelBindInfo;
        bind.resetKey(&bind.getLink());
        break;
    }
    mgr->unlockProcMap();
}

void DemoPlayerZoraRide::leave_() {
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 &= ~0x100;
    mActor->clearModelBindInfo(&mModelBindInfo);
}

void DemoPlayerZoraRide::loadParams_() {}

// NON_MATCHING: register allocation and instruction scheduling differ throughout (values are
// materialised in a different order, some loads and stores are merged or kept in different
// registers, and the identity matrix is copied without redundantly clearing its fourth column).
// The yaw helpers are declared to return s32, so their results come from a register instead of
// the original's hidden return slot, and sead::Mathf::idx2deg folds away the helper call and the
// conversion constant the original loaded from memory. Every expression and the control flow
// match the original. Codegen only.
void DemoPlayerZoraRide::calc_() {
    if (!mActor->getConnectedCalcParent())
        return;

    if (!mIsSetUp) {
        mModelBindInfo.mBoneName = "Saddle";
        mModelBindInfo.mKey.getKey().reset();
        mModelBindInfo.mBindType = 0;
        mModelBindInfo.mMtx = sead::Matrix34f::ident;
        mActor->setModelBindInfo(&mModelBindInfo);
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x10000;
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("RunZoraRide", true,
                                                                            -1.0f);
        mIsSetUp = true;
    }

    static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 &= ~0x100;

    if (mActor->getASList()->invokeSequenceFunction(0, 1, &ksys::as::Sequence::isPlaying)) {
        if (mActor->getASList()->getCurrentASName(0, 1) == "AimHorseLowerF") {
            static_cast<uking::act::Player*>(mActor)->stopSlot0Layer1AS(-1.0f);
        } else if (mActor->getASList()->getCurrentASName(0, 1) == "AimHorseLowerB" ||
                   mActor->getASList()->getCurrentASName(0, 1) == "AimHorseLowerWaitB") {
            auto* player = static_cast<uking::act::Player*>(mActor);
            if (player->mEquipmentTypeName == player->getEquipmentTypeName(0) &&
                !(player->mPlayerFlags0 & 8)) {
                player->playSlot0Layer1AS("AimHorseLowerBtoF", -1.0f, false);
            } else {
                const s32 facing_yaw_idx = player->getFacingYawIdx();
                const s32 camera_yaw_idx = uking::act::getCameraYawIdx();

                const u32 diff = uking::act::cYawIdxMask & (facing_yaw_idx - camera_yaw_idx);
                const f32 angle = sead::Mathf::idx2deg(diff);
                mActor->getASList()->setObjectValue(6, 0, angle);
                player->playSlot0Layer1AS("AimHorseLowerTurnB", -1.0f, false);
            }
        } else if (mActor->getASList()->getCurrentASName(0, 1) == "AimHorseLowerBtoF" ||
                   mActor->getASList()->getCurrentASName(0, 1) == "AimHorseLowerTurnB") {
            if (mActor->getASList()->isASFinished(0, 1))
                static_cast<uking::act::Player*>(mActor)->stopSlot0Layer1AS(-1.0f);
        }
    }

    if (mActor->getASList()->invokeSequenceFunction(1, 1, &ksys::as::Sequence::isPlaying)) {
        if (mActor->getASList()->getCurrentASName(1, 1) == "DamageS") {
            if (mActor->getASList()->isASFinished(1, 1))
                static_cast<uking::act::Player*>(mActor)->stopUpperBodyAS(true);
        }
    }
}

}  // namespace uking::action
