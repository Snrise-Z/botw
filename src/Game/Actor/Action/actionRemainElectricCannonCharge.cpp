#include "Game/Actor/Action/actionRemainElectricCannonCharge.h"

#include <math/seadVector.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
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

RemainElectricCannonCharge::RemainElectricCannonCharge(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

RemainElectricCannonCharge::~RemainElectricCannonCharge() = default;

bool RemainElectricCannonCharge::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: clang schedules the game data flag lookup ahead of building its key string and
// materialises the string literal's address differently. The values read and written are identical.
void RemainElectricCannonCharge::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer = 0.0f;

    mChargeCoreELink = ksys::eft::searchAndEmitELink(getActor(), "ChargeCore");
    setEffectParams(mChargeCoreELink, getActor()->getMtx().getTranslation(), 0.0f);

    bool* is_played = &mIsPlayedDemo709_0;
    if (auto* mgr = ksys::gdt::Manager::instance()) {
        auto& param = mgr->getParamBypassPerm();
        param.get().getBuffer()->getBool2(is_played, "IsPlayed_Demo709_0",
                                          param.shouldCheckPermissions(), true);
    }

    if (!*is_played) {
        mEvent.initWithName(getActor(), "Demo709_0", "Demo709_0");
        mEvent.loadEvent();
    }

    mFlags.set(Flag::Changeable);
}

void RemainElectricCannonCharge::leave_() {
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

    if (mEvent.isLoaded())
        mEvent.unloadEvent();
}

void RemainElectricCannonCharge::loadParams_() {
    getStaticParam(&mChargeTime_s, "ChargeTime");
}

void RemainElectricCannonCharge::calc_() {
    ksys::Timer::update(&mTimer, 1.0f);

    setEffectParams(mChargeCoreELink, getActor()->getMtx().getTranslation(),
                    mTimer / *mChargeTime_s);

    if (mTimer >= *mChargeTime_s)
        setFinished();

    if (!mIsPlayedDemo709_0) {
        mEvent.sendMessageToEventMgrActor(getActor());
        mIsPlayedDemo709_0 = true;
    }
}

}  // namespace uking::action
