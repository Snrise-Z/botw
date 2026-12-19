#include "Game/Actor/Player/Action/actionPlayerPullSword.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadDelegate.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actWeapon.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actNearestActorSearch.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/ControllerEnableMgr.h"
#include "KingSystem/System/Rumble.h"

namespace uking::action {

namespace {
/// The weapon slot that holds the sword.
constexpr s32 cSwordSlot = 3;
/// The command id of the generic action prompt (shown as the A button by default).
constexpr s32 cActionCommand = 0;
/// The command id of the Master Sword pull prompt shown while the sword is being pulled.
constexpr s32 cPullSwordCommand = 0xe;

/// The player is a combat actor in the original class hierarchy, which is not modelled yet: our
/// PlayerBase derives from Actor directly. All actor classes start at offset 0, so the cast is a
/// no-op.
uking::act::CombatActor* asCombatActor(uking::act::Player* player) {
    return reinterpret_cast<uking::act::CombatActor*>(player);
}
}  // namespace

PlayerPullSword::PlayerPullSword(const InitArg& arg) : PlayerAction(arg) {}

bool PlayerPullSword::isChangeable() const {
    return false;
}

void PlayerPullSword::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x80;
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->actionCommon();

    mState = WaitForPull;
    static_cast<uking::act::Player*>(mActor)->mActionTimer.reset(0.0f);
    static_cast<uking::act::Player*>(mActor)->mSwordPullTimer.reset(0.0f, 1.0f);

    auto* life = static_cast<uking::act::Player*>(mActor)->getLife();
    const s32 life_value = life ? *life : 1;
    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady =
        life_value - static_cast<uking::act::Player*>(mActor)->getExtraLife() >= *mSuccessLife_s;

    uking::act::PlayerInfo::instance()->saveLifeInfoForSwordPull();
    static_cast<uking::act::Player*>(mActor)->mExtraLife = 0;
    uking::ControllerEnableMgr::instance()->setEnabledOverride(1, true);
}

void PlayerPullSword::leave_() {
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags &= ~0x10000000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags &= ~0x20000000;

    if (mState != Finished) {
        asCombatActor(static_cast<uking::act::Player*>(mActor))->releaseWeapon(cSwordSlot);
        static_cast<uking::act::Player*>(mActor)->getWeapons()->setSlotActive(cSwordSlot, true);
    }

    static_cast<uking::act::Player*>(mActor)->getASList()->applyPartialAnmBoneTargets();

    if (!(ksys::evt::Manager::instance()->getFlags() & 0x40))
        uking::ControllerEnableMgr::instance()->clearEnabledOverride(1);
}

void PlayerPullSword::loadParams_() {
    getStaticParam(&mLifeDecInterval1_s, "LifeDecInterval1");
    getStaticParam(&mLifeDecInterval2_s, "LifeDecInterval2");
    getStaticParam(&mLifeDecInterval3_s, "LifeDecInterval3");
    getStaticParam(&mLifeDecInterval4_s, "LifeDecInterval4");
    getStaticParam(&mLifeDecInterval5_s, "LifeDecInterval5");
    getStaticParam(&mInterruptInterval_s, "InterruptInterval");
    getStaticParam(&mSuccessLife_s, "SuccessLife");
}

void PlayerPullSword::updatePullTimerAndFailure() {
    static_cast<uking::act::Player*>(mActor)->mSwordPullTimer.update();

    const f32 time = static_cast<uking::act::Player*>(mActor)->mSwordPullTimer.value;

    f32 life_dec_interval = 0.0f;
    switch (mState) {
    case PullDemo1:
        life_dec_interval = *mLifeDecInterval1_s;
        break;
    case PullDemo2:
        life_dec_interval = *mLifeDecInterval2_s;
        break;
    case PullDemo3:
        life_dec_interval = *mLifeDecInterval3_s;
        break;
    case PullDemo4:
        life_dec_interval = *mLifeDecInterval4_s;
        break;
    case PullDemo5:
        life_dec_interval = *mLifeDecInterval5_s;
        break;
    default:
        break;
    }

    if (time >= life_dec_interval) {
        if (!ksys::gdt::getFlag_Get_MasterSword_FirstFailure() &&
            uking::act::PlayerInfo::instance()->getLifeFromPlayerActor() == 2 &&
            !static_cast<uking::act::Player*>(mActor)->mIsChildActorReady) {
            mState = Failing;
            static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 |= 0x4000000;
            auto* player = static_cast<uking::act::Player*>(mActor);
            player->getASList()->invokeSequenceFunction(
                0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
            player->getASList()->invokeSequenceFunction(
                1, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
            static_cast<uking::act::Player*>(mActor)->mActionTimer.reset(2.0f);
        }

        static_cast<uking::act::Player*>(mActor)->mPlayerFlags6.setBit(32);

        auto* player = static_cast<uking::act::Player*>(mActor);
        f32 life_dec = 0.0f;
        switch (mState) {
        case PullDemo1:
            life_dec = *mLifeDecInterval1_s;
            break;
        case PullDemo2:
            life_dec = *mLifeDecInterval2_s;
            break;
        case PullDemo3:
            life_dec = *mLifeDecInterval3_s;
            break;
        case PullDemo4:
            life_dec = *mLifeDecInterval4_s;
            break;
        case PullDemo5:
            life_dec = *mLifeDecInterval5_s;
            break;
        default:
            break;
        }

        const f32 new_time = time - life_dec;
        player->mSwordPullTimer.value = new_time;
        player->mSwordPullTimer.previous_value = new_time;
    }
}

// NON_MATCHING: clang gives the nearest-actor search, its result pointer and the Delegate1
// different stack slots (in the original the delegate sits directly below the frame pointer) and
// schedules the weapon type check differently; the operations are the same.
void equipNearestMasterSword(ksys::act::ai::ActionBase* action) {
    auto* proc_mgr = ksys::act::BaseProcMgr::instance();
    if (!proc_mgr)
        return;

    ksys::act::BaseProc* found = nullptr;
    ksys::act::NearestActorSearch search("", action->getActor(), &found, sead::Vector3f::zero);
    sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
        &search, &ksys::act::NearestActorSearch::search);
    const ksys::act::BaseProcMgr::ProcFilters no_filters{};

    proc_mgr->forEachProc("Weapon_Sword_070", delegate, no_filters);

    if (!found)
        return;

    if (!found->checkDerivedRuntimeTypeInfo(uking::act::Weapon::getRuntimeTypeInfoStatic()))
        return;

    asCombatActor(static_cast<uking::act::Player*>(action->getActor()))
        ->equipWeapon(cSwordSlot, static_cast<uking::act::Weapon*>(found), false, true);
    static_cast<uking::act::Player*>(action->getActor())
        ->getWeapons()
        ->setSlotActive(cSwordSlot, false);
}

void PlayerPullSword::calc_() {
    if (uking::act::PlayerInfo::instance()->getLifeFromPlayerActor() == 0) {
        if (mState != Dead) {
            mState = Dead;
            static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x100;
            static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 |= 0x1;
            static_cast<uking::act::Player*>(mActor)->getASList()->playAS("MasterSwordDead", -1.0f);
            asCombatActor(static_cast<uking::act::Player*>(mActor))->releaseWeapon(cSwordSlot);
        }
    }

    static_cast<uking::act::Player*>(mActor)->getASList()->setObjectStateFlag(0x42, 0x21, true, 0);

    switch (mState) {
    case WaitForPull:
    case Finished:
    case Cancelling:
    case Cancelled:
    case Failing:
    case Dead:
        break;
    default:
        updatePullTimerAndFailure();
        if (!uking::isPlayerActionButtonHold(static_cast<uking::act::Player*>(mActor)->mController,
                                             cActionCommand)) {
            static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 |= 0x4000000;
            mState = Cancelling;
            static_cast<uking::act::Player*>(mActor)->getASList()->playAS("Demo300_0-C02-Link-A-0",
                                                                          -1.0f);
            asCombatActor(static_cast<uking::act::Player*>(mActor))->releaseWeapon(cSwordSlot);
        }
        break;
    }

    if (!(static_cast<uking::act::Player*>(mActor)->mActionTimer.value <= sead::Mathf::epsilon()))
        static_cast<uking::act::Player*>(mActor)->mActionTimer.update();

    if (mState == WaitForPull) {
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags |= 0x10000000;
        if (uking::isPlayerActionButtonTrig(static_cast<uking::act::Player*>(mActor)->mController,
                                            cPullSwordCommand)) {
            static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 &= ~0x4000000;
            mState = Cancelled;
        }
    } else {
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags &= ~0x10000000;
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags |= 0x20000000;
    }

    if (mState != WaitForPull && mState != Finished && mState != Cancelling)
        static_cast<uking::act::Player*>(mActor)->mDoCommand = cPullSwordCommand;

    switch (static_cast<State>(mState)) {
    case WaitForPull:
        static_cast<uking::act::Player*>(mActor)->mDoCommand = cPullSwordCommand;
        if (!uking::isPlayerActionButtonTrig(static_cast<uking::act::Player*>(mActor)->mController,
                                             cActionCommand))
            return;

        uking::ui::requestDoCommand(cPullSwordCommand);

        if (ksys::gdt::getFlag_Get_MasterSword_FirstFailure() ||
            uking::act::PlayerInfo::instance()->getLifeFromPlayerActor() != 1) {
            mState = PullDemo1;
            static_cast<uking::act::Player*>(mActor)->getASList()->playAS("Demo300_0-C01-Link-A-1",
                                                                          -1.0f);
            equipNearestMasterSword(this);
            return;
        }

        mState = Failing;
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 |= 0x4000000;
        {
            auto* player = static_cast<uking::act::Player*>(mActor);
            player->getASList()->invokeSequenceFunction(
                0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
            player->getASList()->invokeSequenceFunction(
                1, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
        }
        static_cast<uking::act::Player*>(mActor)->mActionTimer.reset(2.0f);
        return;

    case PullDemo1:
        if (!static_cast<uking::act::Player*>(mActor)->getASList()->isASFinished(0, 0))
            return;
        ksys::Rumble::instance()->start(1, 1);
        mState = PullDemo2;
        static_cast<uking::act::Player*>(mActor)->getASList()->playAS("Demo300_0-C01-Link-A-2",
                                                                      -1.0f);
        return;

    case PullDemo2:
        if (!static_cast<uking::act::Player*>(mActor)->getASList()->isASFinished(0, 0))
            return;
        ksys::Rumble::instance()->start(1, 1);
        mState = PullDemo3;
        static_cast<uking::act::Player*>(mActor)->getASList()->playAS("Demo300_0-C01-Link-A-3",
                                                                      -1.0f);
        return;

    case PullDemo3:
        if (!static_cast<uking::act::Player*>(mActor)->getASList()->isASFinished(0, 0))
            return;
        ksys::Rumble::instance()->start(1, 1);
        mState = PullDemo4;
        static_cast<uking::act::Player*>(mActor)->getASList()->playAS("Demo300_0-C01-Link-A-4",
                                                                      -1.0f);
        return;

    case PullDemo4:
        if (!static_cast<uking::act::Player*>(mActor)->getASList()->isASFinished(0, 0))
            return;
        ksys::Rumble::instance()->start(1, 1);
        mState = PullDemo5;
        static_cast<uking::act::Player*>(mActor)->getASList()->playAS("Demo300_0-C01-Link-A-5",
                                                                      -1.0f);
        return;

    case PullDemo5:
        if (!static_cast<uking::act::Player*>(mActor)->getASList()->isASFinished(0, 0))
            return;
        ksys::Rumble::instance()->start(2, 1);
        mState = Finished;
        setFinished();
        return;

    case Finished:
        setFinished();
        return;

    case Cancelling:
        if (static_cast<uking::act::Player*>(mActor)->getASList()->isASFinished(0, 0))
            setFailed();
        return;

    case Cancelled:
        setFailed();
        return;

    case Failing:
        if (static_cast<uking::act::Player*>(mActor)->mActionTimer.value <= sead::Mathf::epsilon())
            setFailed();
        return;

    case Dead:
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags2 |= 0x4000000;
        setFailed();
        return;
    }
}

}  // namespace uking::action
