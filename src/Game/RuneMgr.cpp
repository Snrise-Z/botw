#include "Game/RuneMgr.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Event/EventMgr.h"
#include "Game/MagneMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Graphics/Graphics.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/uiScreenBaseEx.h"
#include "KingSystem/Utils/Thread/MessageAck.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"

namespace uking {

namespace {
/// Set on a remote bomb slot while the bomb in it is exploding.
constexpr u8 cSlotStateExploding = 1 << 3;

/// The screen id the camera rune's scope is loaded under.
constexpr s32 cScopeScreenId = 4;

/// Returns the scope screen, or null if it has not been loaded yet.
ksys::ui::ScreenBaseEx* getScopeScreen() {
    return sead::DynamicCast<ksys::ui::ScreenBaseEx>(
        eui::ScreenMgr::instance()->getScreen(cScopeScreenId));
}
}  // namespace

SEAD_SINGLETON_DISPOSER_IMPL(RuneMgr)

// NON_MATCHING: the compiler merges and reorders some of the zero stores that initialise the
// bomb cooldown timers, so the store order differs; the resulting field values are identical.
RuneMgr::RuneMgr() : mTransceiver(*this) {
    mBombCooldownTimers[0].mThreshold = 1.0f;
    mBombCooldownTimers[1].mThreshold = 1.0f;
    mCurrentItem = -1;
    mCanUseRuneCheckRequested = false;
    mScopeRequested = false;
    mHandledRequested = false;
    mScopeCancelRequested = false;
    mPutAwayRequested = false;
    mRemoteBombStates[0] = 0;
    mRemoteBombStates[1] = 0;
    mPrevRemoteBombStates[0] = 0;
    mPrevRemoteBombStates[1] = 0;
}

RuneMgr::~RuneMgr() {
    if (&mScreen == ksys::Graphics::instance()->getRegisteredScreen()) {
        ksys::Graphics::instance()->unregisterScreen(&mScreen);
        mScreen.mRegistered = false;
    }

    mRuneTargetActor = nullptr;
    mDelayedSelectActor = nullptr;
    mStateFlags &= ~(DelayedSelectPending | DelayedSelectTimerRunning);
}

bool RuneMgr::isRuneReady() {
    return mScreen.mRegistered;
}

void RuneMgr::requestCanUseRuneCheck() {
    mCanUseRuneCheckLock.lock();
    mCanUseRuneCheckRequested = true;
    mCanUseRuneCheckLock.unlock();
}

void RuneMgr::requestScope() {
    mScopeRequestLock.lock();
    mScopeRequested = true;
    mScopeRequestLock.unlock();
}

void RuneMgr::requestScopeStartup() {
    mScopeRequestLock.lock();
    mScopeRequested = true;
    mScopeRequestLock.unlock();
}

void RuneMgr::requestPutAway() {
    mPutAwayLock.lock();
    mPutAwayRequested = true;
    mPutAwayLock.unlock();
}

void RuneMgr::setHandled() {
    mHandledLock.lock();
    mHandledRequested = true;
    mHandledLock.unlock();
}

void RuneMgr::requestScopeCancel() {
    mScopeCancelLock.lock();
    mScopeCancelRequested = true;
    mScopeCancelLock.unlock();
}

s32 RuneMgr::getCurrentItem() {
    mCurrentItemLock.lock();
    const s32 item = mCurrentItem;
    mCurrentItemLock.unlock();
    return item;
}

void RuneMgr::setCurrentItem(s32 item) {
    mCurrentItemLock.lock();
    mCurrentItem = item;
    mCurrentItemLock.unlock();
}

bool RuneMgr::isBombCooldownActive(s32 index) {
    return !ui::isDurationTimerFinished(&getBombCooldownTimer(index));
}

f32 RuneMgr::getBombCooldownProgress(s32 index) {
    return ui::getDurationTimerProgressRate(&getBombCooldownTimer(index));
}

bool RuneMgr::isSelectedRune(s32 rune) {
    return mItemType == rune;
}

// NON_MATCHING: the block that fetches the player when none is passed is laid out out of line
// instead of in line, so the branch polarity and the jump table differ; the results are identical.
bool RuneMgr::checkCanUseRune(s32 rune, uking::act::PlayerBase* player) {
    if (!player) {
        auto* player_info = uking::act::PlayerInfo::instance();
        if (player_info)
            player = player_info->getPlayer();
    }
    if (!player)
        return false;

    if (rune == 0 || rune == 1)
        return player->checkCanUseRemoteBomb();
    if (rune == 3 || rune == 4)
        return player->checkCanUseRuneCommon();

    switch (rune) {
    case 2:
        return player->checkCanUseMagnesis();
    case 5:
        return player->checkCanUseCamera();
    case 6:
        return player->checkCanUseAmiibo();
    case 7:
        return player->checkCanUseMotorcycle();
    default:
        return false;
    }
}

bool RuneMgr::checkIsSelectedRuneAndCanUse(s32 rune, uking::act::PlayerBase* player) {
    if (mItemType != rune)
        return false;
    return checkCanUseRune(rune, player);
}

void RuneMgr::updateSelectedRune(uking::act::PlayerBase* player) {
    if (!uking::event::eventMgrHasActiveEvent() && ksys::gdt::getFlag_ItemLockStartUp_Demo())
        ksys::gdt::setFlag_ItemLockStartUp_Demo(false);

    updateRemoteBombStates(player);

    if (uking::act::return1_0()) {
        // Magnesis grabbed an object while the rune was active, so cancel the rune.
        if ((mStateFlags & RuneActive) && mItemType == 2) {
            auto* magne_mgr = MagneMgr::instance();
            if (magne_mgr && magne_mgr->isMagneGrabbing()) {
                clearRuneActiveState();
                applyRuneStateChange(mItemType, mPrevItemType);
            }
        }

        if (!(mStateFlags & StateChangeApplied))
            mEventFlags = 0;

        mHandledLock.lock();
        mScopeCancelLock.lock();

        if (mHandledRequested || mScopeCancelRequested) {
            if (mHandledRequested) {
                mHandledRequested = false;
                if (mStateFlags & RuneActive)
                    clearRuneActiveState();
            }
            if (mScopeCancelRequested) {
                mScopeCancelRequested = false;
                if (mStateFlags & TelescopeActive)
                    clearTelescopeScopeState();
            }
            applyRuneStateChange(mItemType, mPrevItemType);
            mScopeCancelLock.unlock();
            mHandledLock.unlock();
            return;
        }

        mScopeCancelLock.unlock();
        mHandledLock.unlock();

        mCurrentItemLock.lock();
        const s32 current_item = mCurrentItem;
        if (current_item != mItemType)
            mEventFlags |= ItemChanged;
        if (mEventFlags & ItemChanged) {
            if (mStateFlags & RuneActive)
                clearRuneActiveState();
            applyRuneStateChange(current_item, mItemType);
            mPrevItemType = mItemType;
            mItemType = current_item;
            ksys::gdt::setFlag_PlayerEquipItemType(current_item, false);
        }
        mCurrentItemLock.unlock();
        return;
    }

    mStateFlags = 0;
    mEventFlags = 0;
    mCanUseRuneCheckRequested = false;
    mScopeRequested = false;
    mHandledRequested = false;
    mScopeCancelRequested = false;
    mItemType = -1;
    mPrevItemType = -1;
    mCurrentItem = -1;

    if (&mScreen == ksys::Graphics::instance()->getRegisteredScreen()) {
        ksys::Graphics::instance()->unregisterScreen(&mScreen);
        mScreen.mRegistered = false;
    }

    mRuneTargetActor = nullptr;
    mDelayedSelectActor = nullptr;
    mStateFlags &= ~(DelayedSelectPending | DelayedSelectTimerRunning);
}

void RuneMgr::updateFromGameData() {
    mStateFlags = 0;
    mEventFlags = 0;
    mCanUseRuneCheckRequested = false;
    mScopeRequested = false;
    mHandledRequested = false;
    mScopeCancelRequested = false;
    mPutAwayRequested = false;

    initRuneSelectionFromPlayerEquipItemType();

    if (&mScreen == ksys::Graphics::instance()->getRegisteredScreen()) {
        ksys::Graphics::instance()->unregisterScreen(&mScreen);
        mScreen.mRegistered = false;
    }

    mRuneTargetActor = nullptr;
    mDelayedSelectActor = nullptr;
    mStateFlags &= ~(DelayedSelectPending | DelayedSelectTimerRunning);

    ksys::Graphics::instance()->setRuneScopeState(false);
    ksys::Graphics::instance()->setRuneScopeType(0);

    if (auto* screen = getScopeScreen())
        screen->close(static_cast<eui::Screen::CloseOption>(-4));

    ui::initDurationTimerSeconds(&mBombCooldownTimers[0], 0.0001f);
    ui::updateDurationTimerAndCheckEnded(&mBombCooldownTimers[0]);
    ui::initDurationTimerSeconds(&mBombCooldownTimers[1], 0.0001f);
    ui::updateDurationTimerAndCheckEnded(&mBombCooldownTimers[1]);
}

void RuneMgr::applyScopeCameraScreenState(bool wants_scope, s32 item_type, bool force_close) {
    if (force_close) {
        ksys::Graphics::instance()->setRuneScopeState(false);
        ksys::Graphics::instance()->setRuneScopeType(0);
        if (auto* screen = getScopeScreen())
            screen->close(static_cast<eui::Screen::CloseOption>(-4));
        return;
    }

    if (wants_scope) {
        switch (item_type) {
        case 2:
            ksys::Graphics::instance()->setRuneScopeState(true);
            ksys::Graphics::instance()->setRuneScopeType(3);
            break;
        case 3:
            ksys::Graphics::instance()->setRuneScopeState(true);
            ksys::Graphics::instance()->setRuneScopeType(4);
            break;
        case 4:
            ksys::Graphics::instance()->setRuneScopeState(true);
            ksys::Graphics::instance()->setRuneScopeType(1);
            break;
        case 5:
            ksys::Graphics::instance()->setRuneScopeType(5);
            ui::createAndLoadScreenIfNeededImpl(cScopeScreenId, nullptr);
            if (auto* screen = getScopeScreen())
                screen->open(static_cast<eui::Screen::OpenOption>(3));
            break;
        }
        return;
    }

    // The original repeats the reset in every case, which makes the compiler jump table the rune.
    switch (item_type) {
    case 5:
        ksys::Graphics::instance()->setRuneScopeType(0);
        if (auto* screen = getScopeScreen())
            screen->close(static_cast<eui::Screen::CloseOption>(-1));
        break;
    case 2:
        ksys::Graphics::instance()->setRuneScopeState(false);
        ksys::Graphics::instance()->setRuneScopeType(0);
        break;
    case 3:
        ksys::Graphics::instance()->setRuneScopeState(false);
        ksys::Graphics::instance()->setRuneScopeType(0);
        break;
    case 4:
        ksys::Graphics::instance()->setRuneScopeState(false);
        ksys::Graphics::instance()->setRuneScopeType(0);
        break;
    case 6:
        ksys::Graphics::instance()->setRuneScopeState(false);
        ksys::Graphics::instance()->setRuneScopeType(0);
        break;
    case 7:
        ksys::Graphics::instance()->setRuneScopeState(false);
        ksys::Graphics::instance()->setRuneScopeType(0);
        break;
    }
}

// NON_MATCHING: the stored item value is selected into a different temporary before it is
// written to the three fields; behaviour is identical.
void RuneMgr::initRuneSelectionFromPlayerEquipItemType() {
    s32 item = ksys::gdt::getFlag_PlayerEquipItemType();
    if (static_cast<u32>(item) > 7)
        item = -1;
    mItemType = item;
    mPrevItemType = item;
    mCurrentItem = item;
}

ksys::act::Actor* RuneMgr::getRuneTargetActor() {
    updateDelayItemSelect();

    if (mStateFlags & DelayedSelectTimerRunning)
        return mDelayedSelectActor;
    if (mStateFlags & DelayedSelectPending)
        return nullptr;
    return mRuneTargetActor;
}

void RuneMgr::resetRemoteBombs() {
    mRemoteBombSlots.resetRemoteBombs();
}

void RuneMgr::updateRemoteBombs() {
    mRemoteBombSlots.updateRemoteBombs();
}

// NON_MATCHING: chooses the unit config name without branching and loads the actor creator and
// heap singletons once, whereas the original chooses the name in branches and loads the singletons
// separately in each outer branch; the selected names and all other operations are identical.
ksys::act::Actor* doSpawnRemoteBomb(RuneMgr::RemoteBombSlotsMaybe* slots, s32 index,
                                    const sead::Matrix34f& mtx, s32 bomb_type,
                                    bool sleep_after_init) {
    RuneMgr::RemoteBombSlotsMaybe::Slot& slot = slots->getSlot(index);

    if (slot.mBombLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess acc;
        ksys::act::acquireActor(&slot.mBombLink, &acc);
        if (!acc.isDeleted())
            return nullptr;
    }

    const bool lv2 = ksys::gdt::getFlag_IsGet_Obj_RemoteBombLv2();

    const char* name;
    if (bomb_type == 2 && uking::act::DamageInfoMgr::enableBoomerangRemoteBombs()) {
        name = lv2 ? "RemoteBombBoomerang2" : "RemoteBombBoomerang";
    } else if (lv2) {
        name = bomb_type == 1 ? "RemoteBombCube2" : "RemoteBomb2";
    } else {
        name = bomb_type == 1 ? "RemoteBombCube" : "RemoteBomb";
    }

    ksys::act::Actor* actor = ksys::act::ActorCreator::instance()->createActor(
        name, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), nullptr, sleep_after_init,
        false);
    if (!actor)
        return nullptr;

    actor->setMatrix(mtx, nullptr);
    if (auto* root_ai = actor->getRootAi())
        root_ai->setI(5);

    slot.mBombLink.acquire(actor, false);
    slot.mState = 0;
    slot.mAttachLink.reset();

    return actor;
}

void stageUnloadLoadSaveRuneInfo() {
    if (!ksys::gdt::getFlag_AmiiboItemOnOff() && ksys::gdt::getFlag_PlayerEquipItemType() == 7) {
        // The amiibo rune is not usable, so fall back to the first rune that has been obtained.
        s32 rune = 0;
        for (; rune < 7; ++rune) {
            if (ui::checkIsGetRune(rune))
                break;
        }
        if (rune < 7)
            ksys::gdt::setFlag_PlayerEquipItemType(rune);
    }

    if (!ksys::aoc::Manager::instance()->hasAoc3() || !ksys::gdt::getFlag_IsGet_Obj_Motorcycle()) {
        if (ksys::gdt::getFlag_PlayerEquipItemType() == 6) {
            // The motorcycle rune is not available, so fall back to another obtained rune.
            s32 rune = 0;
            for (; rune < 6; ++rune) {
                if (ui::checkIsGetRune(rune))
                    break;
            }
            if (rune < 6)
                ksys::gdt::setFlag_PlayerEquipItemType(rune);
        }
    }
}

ksys::act::Actor* RuneMgr::spawnBomb(u8 index, const sead::Matrix34f& mtx, s32 bomb_type,
                                     bool sleep_after_init) {
    return doSpawnRemoteBomb(&mRemoteBombSlots, index, mtx, bomb_type, sleep_after_init);
}

bool RuneMgr::detonateRemoteBomb(u8 index) {
    return mRemoteBombSlots.detonateRemoteBomb(index);
}

void RuneMgr::removeRemoteBomb(u8 index) {
    mRemoteBombSlots.removeRemoteBomb(index);
}

f32 RuneMgr::getRemoteBombDirectionAngleFromActor(u8 index, ksys::act::Actor* actor) {
    return mRemoteBombSlots.getRemoteBombDirectionAngle(index, actor->getMtx().getTranslation());
}

bool RuneMgr::isRemoteBombAlive(u8 index) {
    return mRemoteBombSlots.isRemoteBombAlive(index);
}

bool RuneMgr::isRemoteBombExploding(u8 index) {
    if (!mRemoteBombSlots.isRemoteBombAlive(index))
        return false;
    return (mRemoteBombSlots.getSlot(index).mState & cSlotStateExploding) != 0;
}

void RuneMgr::initTimerDurations() {
    ui::setDurationTimerSeconds(&mBombCooldownTimers[0], 0.0001f);
    ui::setDurationTimerSeconds(&mBombCooldownTimers[1], 0.0001f);
}

// NON_MATCHING: instruction scheduling and register allocation differ (the pending player lookup
// is outlined and the two halves of the logical and are compared in the other order); behaviour
// is identical.
void RuneMgr::updateRemoteBombStates(uking::act::PlayerBase* player) {
    ui::updateDurationTimer(&mBombCooldownTimers[0]);
    ui::updateDurationTimer(&mBombCooldownTimers[1]);

    if (!player) {
        auto* player_info = uking::act::PlayerInfo::instance();
        if (!player_info)
            return;
        player = player_info->getPlayer();
    }
    if (!player)
        return;

    for (s32 i = 0; i < cNumBombs; ++i) {
        s32 state = isRemoteBombAlive(static_cast<u8>(i)) ? 1 : 0;
        if (isRemoteBombExploding(static_cast<u8>(i)))
            state = 2;
        mRemoteBombStates[i] = state;
    }

    for (s32 i = 0; i < cNumBombs; ++i) {
        if (mRemoteBombStates[i] != mPrevRemoteBombStates[i] && mRemoteBombStates[i] == 2) {
            ui::initDurationTimerSeconds(&mBombCooldownTimers[i],
                                         act::getRemoteBombParamForUpgradeLevel(player));
        }
        if (mRemoteBombStates[i] == 1) {
            const sead::Vector3f pos = player->getMtx().getTranslation();
            if (mRemoteBombSlots.getRemoteBombDistance(i, pos) > 100.0f)
                mRemoteBombSlots.removeRemoteBomb(i);
        }
    }

    mPrevRemoteBombStates[0] = mRemoteBombStates[0];
    mPrevRemoteBombStates[1] = mRemoteBombStates[1];
}

// NON_MATCHING: the item type arguments are loaded before the player lookup instead of after it
// and register allocation differs; behaviour is identical.
void RuneMgr::cancelRuneActiveState(uking::act::PlayerBase* player) {
    if (ksys::gdt::getFlag_ItemLockStartUp_Demo())
        return;
    if (!(mStateFlags & RuneActive))
        return;

    clearRuneActiveState();

    if (!player && uking::act::PlayerInfo::instance())
        player = uking::act::PlayerInfo::instance()->getPlayer();

    applyRuneStateChange(mItemType, mPrevItemType);
    mStateFlags |= StateChangeApplied;
}

// NON_MATCHING: the item type arguments are loaded before the player lookup instead of after it
// and register allocation differs; behaviour is identical.
void RuneMgr::cancelRuneScopeState(uking::act::PlayerBase* player) {
    if (ksys::gdt::getFlag_ItemLockStartUp_Demo())
        return;
    if (!(mStateFlags & TelescopeActive))
        return;

    clearTelescopeScopeState();

    if (!player && uking::act::PlayerInfo::instance())
        player = uking::act::PlayerInfo::instance()->getPlayer();

    applyRuneStateChange(mItemType, mPrevItemType);
    mStateFlags |= StateChangeApplied;
}

}  // namespace uking
