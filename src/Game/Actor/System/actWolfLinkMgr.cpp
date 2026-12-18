#include "Game/Actor/System/actWolfLinkMgr.h"

#include <cmath>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actWolfLink.h"
#include "Game/PauseCtrl.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(WolfLinkMgr)

// Game data flag names used to store Wolf Link's state. These are shared strings so that the
// game data manager can be queried either by flag handle or by name.
sead::SafeString sWolfLinkHasBeenUsed("WolfLink_HasBeenUsed");
sead::SafeString sWolfLinkCurrentLife("WolfLink_CurrentLife");
sead::SafeString sWolfLinkCurrentPos("WolfLink_CurrentPos");
sead::SafeString sWolfLinkMaxLife("WolfLink_MaxLife");
sead::SafeString sWolfLinkLastRecordedHearts("WolfLink_LastRecordedHearts");
sead::SafeString sWolfLinkTodayFirstDetectedUID("WolfLink_TodayFirstDetectedUID");
sead::SafeString sWolfLinkDiedToday("WolfLink_DiedToday");

namespace {
/// Default (unregistered) transceiver id the manager falls back to on teardown.
ksys::MesTransceiverId sDefaultMesTransceiverId;
}  // namespace

bool isEventBlockingWolfLink() {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return false;

    if (manager->isActiveEventTimeline())
        return true;

    if (!manager->hasActiveEvent())
        return false;

    if (manager->isActiveEventNameEqualTo("Demo000_0", "") ||
        manager->isActiveEventNameEqualTo("Demo001_0", "") ||
        manager->isActiveEventNameEqualTo("Demo002_0", "") ||
        manager->isActiveEventNameEqualTo("Demo006_0", "") ||
        manager->isActiveEventNameEqualTo("Demo007_1", ""))
        return false;

    return true;
}

WolfLinkMgr::WolfLinkMgr() : mReinitSlot(this, &WolfLinkMgr::init_) {}

// NON_MATCHING: the address of the default transceiver id is formed differently: the original
// keeps the symbol's page address and reads the fields through displacements, clang adds the whole
// offset to the address. The same fields are copied and the rest of the teardown matches.
WolfLinkMgr::~WolfLinkMgr() {
    mProcLink.reset();
    mMesTransceiverId = sDefaultMesTransceiverId;

    if (mProcHandle.isAllocatedOrFailed())
        mProcHandle.deleteProc();

    mProc = nullptr;

    if (mReinitSlot.isConnected())
        ksys::gdt::Manager::instance()->removeReinitCallback(mReinitSlot);
}

// NON_MATCHING: clang emits a normal call to addReinitCallback followed by a return.
void WolfLinkMgr::init() {
    init_(nullptr);
    ksys::gdt::Manager::instance()->addReinitCallback(mReinitSlot);
}

void WolfLinkMgr::init_(ksys::gdt::Manager::ReinitEvent*) {
    auto* mgr = ksys::gdt::Manager::instance();
    mWolfLinkLifeFlag = mgr->getS32Handle(sWolfLinkCurrentLife);
    mWolfLinkPosFlag = mgr->getVec3fHandle(sWolfLinkCurrentPos);
    mWolfLinkMaxLifeFlag = mgr->getS32Handle(sWolfLinkMaxLife);
    mWolfLinkDiedTodayFlag = mgr->getBoolHandle(sWolfLinkDiedToday);
}

s32 WolfLinkMgr::getWolfLinkLife() {
    if (!mProcLink.hasProc() || !mProc)
        return -1;

    s32* life = mProc->getLife();
    if (!life)
        return 1;
    return *life;
}

s32 WolfLinkMgr::getWolfLinkMaxLife() {
    if (!mProcLink.hasProc() || !mProc)
        return -1;

    return mProc->getMaxHp();
}

sead::Vector3f WolfLinkMgr::getWolfLinkPos() {
    if (mProcLink.hasProc() && mProc)
        return mProc->getMtx().getTranslation();

    return sead::Vector3f(NAN, NAN, NAN);
}

bool WolfLinkMgr::isWolfLinkActorFlagSetMaybe() {
    if (mState != State::Active || !mProc)
        return false;

    return static_cast<act::WolfLink*>(mProc)->mFlags.isOnBit(14);
}

bool WolfLinkMgr::isRegisteredWolfLinkSpawned() {
    if (mState == State::Creating)
        return false;

    return mProcLink.hasProc();
}

bool WolfLinkMgr::isRegisteredWolfLinkMissing() {
    if (mState == State::Creating)
        return false;

    return !mProcLink.hasProc();
}

// NON_MATCHING: instruction scheduling and register allocation around the rotation matrix and
// the inst-param pack; the calls, operands and written values match.
bool WolfLinkMgr::requestCreateWolfLink(const sead::Vector3f& pos, u8 flags) {
    if (mState == State::Creating)
        return false;

    if (mProcHandle.isAllocatedOrFailed())
        return false;

    if (mProc) {
        if (mProcLink.hasProc()) {
            mProc->deleteEx(ksys::act::Actor::DeleteType::Normal,
                            ksys::act::BaseProc::DeleteReason::Normal, nullptr);
            mProcLink.reset();
            saveAndUnregisterWolfLink(mProc, false);
        }
    }

    const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
    sead::Vector3f dir(player_pos.x - pos.x, 0.0f, player_pos.z - pos.z);
    dir.normalize();

    const sead::Vector3f right = sead::Vector3f::ey.cross(dir);
    sead::Vector3f right_normalized = right;
    right_normalized.normalize();

    sead::Matrix34f mtx;
    mtx.setBase(0, right_normalized);
    mtx.setBase(1, sead::Vector3f::ey);
    mtx.setBase(2, dir);
    mtx.setTranslation(pos);

    ksys::act::InstParamPack params;
    params->addMatrix(mtx);

    ksys::act::ActorCreator::instance()->requestCreateActor(
        "WolfLink", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mProcHandle, &params,
        nullptr, 2);

    mState = State::Creating;
    mFlags = flags;
    return true;
}

bool WolfLinkMgr::saveAndUnregisterWolfLink(uking::act::Enemy* actor, bool flag) {
    if (mProc != actor)
        return false;

    if (mProcLink.hasProc() && mProc) {
        auto* mgr = ksys::gdt::Manager::instance();
        const sead::Vector3f pos = mProc->getMtx().getTranslation();
        s32* life = mProc->getLife();
        const s32 life_value = life ? *life : 1;
        if (mgr->setS32(life_value, mWolfLinkLifeFlag)) {
            if (mgr->setVec3f(pos, mWolfLinkPosFlag))
                mgr->setBool(life_value < 1, mWolfLinkDiedTodayFlag);
        }
    }

    if (!flag) {
        mProc->deleteEx(ksys::act::Actor::DeleteType::Normal,
                        ksys::act::BaseProc::DeleteReason::Normal, nullptr);
    }

    mState = State::None;
    mProc = nullptr;
    mProcLink.reset();
    return true;
}

void WolfLinkMgr::storeWolfLink() {
    if (mState != State::EventBlocked && mState != State::Active)
        return;

    if (mProc) {
        auto* mgr = ksys::gdt::Manager::instance();
        const sead::Vector3f pos = mProc->getMtx().getTranslation();
        s32* life = mProc->getLife();
        const s32 life_value = life ? *life : 1;
        if (mgr->setS32(life_value, mWolfLinkLifeFlag)) {
            if (mgr->setVec3f(pos, mWolfLinkPosFlag))
                mgr->setBool(life_value < 1, mWolfLinkDiedTodayFlag);
        }
    }

    if (s32* life = mProc->getLife()) {
        const s32 life_value = *life;
        saveAndUnregisterWolfLink(mProc, false);
        if (life_value < 1)
            return;
    } else {
        saveAndUnregisterWolfLink(mProc, false);
    }

    mState = State::Stored;
}

void WolfLinkMgr::respawnStoredWolfLink() {
    if (mState != State::Stored)
        return;

    if (uking::event::eventMgrHasActiveEvent()) {
        mState = State::WaitingToRecreate;
        return;
    }

    requestCreateWolfLinkFromGameData();
}

// NON_MATCHING: instruction selection for the flag argument differs: the original materialises it
// with a byte mask and a 64-bit move for zero, clang with a 32-bit move. The flag value, every
// comparison and the call are identical.
bool WolfLinkMgr::recreateWolfLinkAtCurrentPos(bool flag) {
    if (mState != State::Active)
        return false;

    if (!mProc)
        return false;

    if (!mProcLink.hasProc())
        return false;

    u8 flags = 0;
    if (flag) {
        // The bit index is kept on the stack in the original; recreate Wolf Link with the flag
        // bit that lets initWolfLinkLife restore his life to the maximum.
        volatile s32 bit = 1;
        flags = static_cast<u8>(1 << bit);
    }

    const sead::Vector3f pos = mProc->getMtx().getTranslation();
    return requestCreateWolfLink(pos, flags);
}

// NON_MATCHING: clang initialises the position/life locals after loading the game data manager
// and clears the flag argument with a 32-bit move instead of a 64-bit one; the calls, checks and
// results match.
bool WolfLinkMgr::requestCreateWolfLinkFromGameData() {
    sead::Vector3f pos(NAN, NAN, NAN);
    s32 life = -1;

    auto* mgr = ksys::gdt::Manager::instance();
    if (!mgr)
        return false;

    if (!mgr->getVec3f(mWolfLinkPosFlag, &pos))
        return false;

    if (!mgr->getS32(mWolfLinkLifeFlag, &life))
        return false;

    if (std::isnan(pos.x) || std::isnan(pos.y) || std::isnan(pos.z) || life < 1)
        return false;

    return requestCreateWolfLink(pos, 0);
}

// NON_MATCHING: clang reuses the message send's result instead of keeping the success flag
// across the call; the acquire, id lookup and message send match.
bool WolfLinkMgr::sendWhistleMessageToWolfLink(ksys::act::Actor* actor) {
    if (mState != State::Active)
        return false;

    if (!mProcLink.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mProcLink, &accessor))
        return false;

    actor->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0), actor, true);
    return true;
}

void WolfLinkMgr::postCalc() {
    if (uking::PauseCtrl::instance()->doNotFreezeScene())
        return;

    switch (mState) {
    case State::Creating:
        updateWolfLinkCreationState();
        break;
    case State::Active:
        saveWolfLinkStateToGameData();
        break;
    case State::EventBlocked:
        if (mProc) {
            if (isEventBlockingWolfLink())
                return;
            mProc->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
            mProc->getEventBlocked().store(false);
            mState = State::Active;
        } else {
            mState = State::None;
        }
        break;
    case State::WaitingToRecreate:
        if (!uking::event::eventMgrHasActiveEvent())
            requestCreateWolfLinkFromGameData();
        break;
    default:
        break;
    }
}

void WolfLinkMgr::updateWolfLinkCreationState() {
    if (!mProcHandle.isAllocatedOrFailed())
        return;

    if (mProcHandle.isProcReady()) {
        uking::act::Enemy* enemy =
            sead::DynamicCast<uking::act::Enemy>(mProcHandle.releaseAndWakeProc());
        if (!enemy)
            return;

        initWolfLinkLife(enemy);
        mState = State::Active;
    } else if (mProcHandle.hasProcCreationFailed()) {
        mProcHandle.deleteProcIfFailed();
        mState = State::CreateFailed;
    }
}

void WolfLinkMgr::saveWolfLinkStateToGameData() {
    if (!mProc) {
        mState = State::None;
        return;
    }

    if (!mProcLink.hasProc()) {
        saveAndUnregisterWolfLink(mProc, false);
        return;
    }

    if (mProc) {
        auto* mgr = ksys::gdt::Manager::instance();
        const sead::Vector3f pos = mProc->getMtx().getTranslation();
        s32* life = mProc->getLife();
        const s32 life_value = life ? *life : 1;
        if (mgr->setS32(life_value, mWolfLinkLifeFlag)) {
            if (mgr->setVec3f(pos, mWolfLinkPosFlag))
                mgr->setBool(life_value < 1, mWolfLinkDiedTodayFlag);
        }
    }

    if (isEventBlockingWolfLink()) {
        mState = State::EventBlocked;
        mProc->getEventBlocked().store(true);
    }
}

// NON_MATCHING: register allocation differs and clang folds the redundant second clamp of the
// max life (the value is already in range); the clamped values, game data writes and actor fields
// match.
void WolfLinkMgr::initWolfLinkLife(uking::act::Enemy* actor) {
    auto* mgr = ksys::gdt::Manager::instance();
    if (!mgr)
        return;

    s32 hearts = 0;
    mgr->getParam().get().getS32(&hearts, sWolfLinkLastRecordedHearts);

    const s32 rounded_hearts = hearts + (hearts < 0 ? -6 : 0);
    const s32 max_life = sead::Mathi::clamp((rounded_hearts + 3) / 4 * 4, 0xc, 0x50);
    mgr->setS32(max_life, mWolfLinkMaxLifeFlag);

    s32 life = max_life;
    // Kept volatile so the bit index stays on the stack, as in the original.
    volatile s32 bit = 1;
    if ((mFlags & (1 << bit)) == 0) {
        bit = 2;
        if ((mFlags & (1 << bit)) == 0)
            mgr->getS32(mWolfLinkLifeFlag, &life);
    }

    if (life < 1)
        life = 0xc;

    mgr->setS32(life, mWolfLinkLifeFlag);
    auto* wolf_link = static_cast<act::WolfLink*>(actor);
    wolf_link->mLife = life;
    wolf_link->mMaxLife = sead::Mathi::clamp(max_life, 0xc, 0x50);
    mProc = wolf_link;
    mMesTransceiverId = *actor->getMesTransceiverId();
    mProcLink.acquire(actor, false);
}

}  // namespace uking
