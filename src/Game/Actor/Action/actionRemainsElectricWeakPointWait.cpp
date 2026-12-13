#include "Game/Actor/Action/actionRemainsElectricWeakPointWait.h"

#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Damage/actDamageManager.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actNearestActorSearch.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

namespace {

// Game data prefix and the suffixes that identify the four weak points of the relic.
sead::SafeString sWeakPointLifeName("Electric_Relic_WeakPointLife");
sead::SafeArray<sead::SafeString, 4> sWeakPointNames = {{"FL", "FR", "BL", "BR"}};

// The weak points are actors with this name.
sead::FixedSafeString<64> sWeakPointActorName("Npc_oasis033");

}  // namespace

RemainsElectricWeakPointWait::RemainsElectricWeakPointWait(const InitArg& arg)
    : Action(arg),
      mMessageTransceiver(mActor ? static_cast<ksys::MessageTransceiverTxOnly::IHandler*>(mActor) :
                                   nullptr) {}

RemainsElectricWeakPointWait::~RemainsElectricWeakPointWait() = default;

// NON_MATCHING: the original keeps the weak point name strings in a larger file-local object, so
// it addresses them through that object's base; this build has them as separate globals and the
// register allocation differs. The operations are the same.
bool RemainsElectricWeakPointWait::init_(sead::Heap* heap) {
    const char* unique_name = mActor->getUniqueName();
    if (unique_name) {
        const sead::SafeString name(unique_name);
        // The unique name ends with the weak point suffix (e.g. "..._FL").
        for (s32 i = 0; i < 4; ++i) {
            if (name.endsWith(sWeakPointNames[i])) {
                mIndex = i;
                break;
            }
        }
    }

    return true;
}

// NON_MATCHING: only the stack slots reserved for the nearest-actor-search local, its result and
// the delegate differ, and the register allocation follows from that; the operations are the same.
void RemainsElectricWeakPointWait::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* damage_mgr = sead::DynamicCast<uking::act::DamageManager>(mActor->getDamageMgr()))
        damage_mgr->addDamageCallback(0, &mDamageCallback);

    if (auto* proc_mgr = ksys::act::BaseProcMgr::instance()) {
        if (!mProcLink.hasProc()) {
            ksys::act::BaseProc* proc = nullptr;
            ksys::act::NearestActorSearch search("isGuard", mActor, &proc, sead::Vector3f::zero);
            sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
                &search, &ksys::act::NearestActorSearch::search);
            proc_mgr->forEachProc(sWeakPointActorName, delegate,
                                  ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
            if (proc)
                mProcLink.acquire(proc, false);
        }
    }

    if (mIndex >= 0 && ksys::gdt::Manager::instance()) {
        sead::FormatFixedSafeString<32> name("%s_%s", sWeakPointLifeName.cstr(),
                                             sWeakPointNames[mIndex].cstr());
        s32 life = 0;
        ksys::gdt::Manager::instance()->getParam().get().getS32(&life, name);
        if (s32* life_ptr = mActor->getLife())
            *life_ptr = life;
    }

    uking::act::setTgIgnoreObstacle(mActor, true);
}

void RemainsElectricWeakPointWait::leave_() {
    ksys::act::ai::Action::leave_();
}

void RemainsElectricWeakPointWait::loadParams_() {}

// NON_MATCHING: the stack frame is smaller than the original's because the sound handle
// temporaries reuse the slots of the nearest-actor-search local; register allocation follows.
void RemainsElectricWeakPointWait::calc_() {
    if (!mProcLink.hasProc()) {
        if (auto* proc_mgr = ksys::act::BaseProcMgr::instance()) {
            if (!mProcLink.hasProc()) {
                ksys::act::BaseProc* proc = nullptr;
                ksys::act::NearestActorSearch search("isGuard", mActor, &proc,
                                                     sead::Vector3f::zero);
                sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
                    &search, &ksys::act::NearestActorSearch::search);
                proc_mgr->forEachProc(sWeakPointActorName, delegate,
                                      ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
                if (proc)
                    mProcLink.acquire(proc, false);
            }
        }
    }

    syncElectricRelicWeakPointLifeWithGameData(this);

    if (auto* damage_mgr = mActor->getDamageMgr()) {
        if (static_cast<s32>(damage_mgr->getDamage()) >= 1) {
            s32* life = mActor->getLife();
            if (*life > 0) {
                ksys::snd::searchAndEmitSLink(mActor, "WeakpointAttack_BL", false);
            } else {
                ksys::snd::searchAndEmitSLink(mActor, "WeakpointBreak", false);
                ksys::xlink::xlinkSearchAndEmit(mActor, "Disappear", ksys::xlink::SearchType::Both,
                                                nullptr);
                if (mProcLink.hasProc()) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(&mProcLink, &accessor);
                    mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                                    ksys::MessageType(0x08800000), nullptr, true);
                }
            }
        }
    }
}

}  // namespace uking::action
