#include "Game/Actor/Action/actionRemainElectricCannonBeamHerald.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

namespace {

/// Points an emitted ELink event at `pos` and gives it a uniform scale of `scale`.
void setEffectParams(xlink2::HandleELink& handle, const sead::Vector3f& pos, f32 scale) {
    auto* event = handle.getEvent();
    if (!event || event->getCreateId() != u32(handle.getCreateId()))
        return;

    // xlink2::EventELink::mDelayEmitParam is private and directly follows the Event base.
    auto* params = reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(
        reinterpret_cast<u8*>(event) + sizeof(xlink2::Event));
    params->position = pos;
    params->scale = sead::Vector3f(scale, scale, scale);
    params->flag1.setBit(2);
}

}  // namespace

// NON_MATCHING: clang initialises the LockOnEffects member through an adjusted base pointer and
// schedules the member stores in a different order; every field is initialised identically.
RemainElectricCannonBeamHerald::RemainElectricCannonBeamHerald(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

RemainElectricCannonBeamHerald::~RemainElectricCannonBeamHerald() = default;

bool RemainElectricCannonBeamHerald::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: clang groups the delay-emit parameter stores differently and recomputes the
// game-data flag's address per branch; the values written and the logic are identical.
void RemainElectricCannonBeamHerald::enter_(ksys::act::ai::InlineParamPack* params) {
    mHeraldTimer = *mHeraldTime_s;

    mChargeCoreELink = ksys::eft::searchAndEmitELink(getActor(), "ChargeCore");
    setEffectParams(mChargeCoreELink, getActor()->getMtx().getTranslation(), 1.0f);

    mLockOnEffects.mIsNotProtected = !*mWillBeProtected_d;
    mLockOnEffects.start(getActor());

    bool* is_played = &mIsPlayedDemo721_0;
    if (auto* mgr = ksys::gdt::Manager::instance()) {
        auto& param = mgr->getParamBypassPerm();
        param.get().getBuffer()->getBool2(is_played, "IsPlayed_Demo721_0",
                                          param.shouldCheckPermissions(), true);
    }

    if (!*is_played) {
        mEvent.initWithName(getActor(), "Demo721_0", "Electlic_Attack");
        mEvent.loadEvent();
        mHeraldTimer += 30.0f;
    }

    mFlags.set(Flag::Changeable);
}

void RemainElectricCannonBeamHerald::leave_() {
    {
        auto* event = mChargeCoreELink.getEvent();
        if (event != nullptr && event->getCreateId() == u32(mChargeCoreELink.getCreateId())) {
            auto* user = event->getUserInstance();
            user->checkAndErrorCallInCalc(
                "HandleELink::fade(%s)",
                xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
            user->printLogFadeOrKill(
                mChargeCoreELink.getEvent(), "HandleELink::fade(%s)",
                xlink2::solveOffset<char>(
                    mChargeCoreELink.getEvent()->getAssetCallTable()->keyNamePos));
            mChargeCoreELink.getEvent()->fade(-1);
        }
    }

    mLockOnEffects.fade(getActor());

    if (mEvent.isLoaded())
        mEvent.unloadEvent();
}

void RemainElectricCannonBeamHerald::loadParams_() {
    getStaticParam(&mHeraldTime_s, "HeraldTime");
    getDynamicParam(&mWillBeProtected_d, "WillBeProtected");
}

// NON_MATCHING: clang merges the delay-emit position/scale stores into different register pairs;
// the values written and the logic are identical.
void RemainElectricCannonBeamHerald::calc_() {
    setEffectParams(mChargeCoreELink, getActor()->getMtx().getTranslation(), 1.0f);

    ksys::Timer::update(&mHeraldTimer, -1.0f);

    if (mHeraldTimer <= 30.0f) {
        if (!mIsPlayedDemo721_0) {
            mEvent.sendMessageToEventMgrActor(getActor());
            mIsPlayedDemo721_0 = true;
        }
    }

    if (mHeraldTimer <= 0.0f)
        setFinished();

    if (auto* player_info = uking::act::PlayerInfo::instance())
        player_info->getPlayerPos();

    mLockOnEffects.mScale = sead::Mathf::clampMax(mHeraldTimer / *mHeraldTime_s, 1.0f);
    mLockOnEffects.mIsNotProtected = !*mWillBeProtected_d;
}

}  // namespace uking::action
