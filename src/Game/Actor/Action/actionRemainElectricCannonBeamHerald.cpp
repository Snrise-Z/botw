#include "Game/Actor/Action/actionRemainElectricCannonBeamHerald.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

namespace {

bool isHandleValid(xlink2::Handle& handle) {
    auto* event = handle.getEvent();
    return event && event->getCreateId() == u32(handle.getCreateId());
}

/// Points an emitted ELink event at `pos` and gives it a uniform scale of `scale`.
void setEffectParams(xlink2::HandleELink& handle, const sead::Vector3f& pos, f32 scale) {
    if (!isHandleValid(handle))
        return;

    auto* event = static_cast<xlink2::EventELink*>(handle.getEvent());
    auto& params = event->getDelayEmitParam();
    params.position = pos;
    params.scale = sead::Vector3f(scale, scale, scale);
    params.flag1.setBit(2);
}

void setEffectParams(eft::Effect& effect, const sead::Vector3f& pos, f32 scale) {
    setEffectParams(effect.mELink, pos, scale);
    if (isHandleValid(effect.mSLink))
        static_cast<xlink2::EventSLink*>(effect.mSLink.getEvent())->setPos(pos);
}

void fadeELink(xlink2::HandleELink& handle) {
    if (!isHandleValid(handle))
        return;

    auto* event = handle.getEvent();
    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleELink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleELink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(-1);
}

sead::Vector3f getLockOnPosition() {
    auto pos = uking::act::getPlayerPosition();
    pos.y += 1.0f;
    return pos;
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

// NON_MATCHING: Clang pairs the stores for the game-data key and loads the parameter buffer
// before constructing the key.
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
    fadeELink(mChargeCoreELink);
    mLockOnEffects.fade(getActor());

    if (mEvent.isLoaded())
        mEvent.unloadEvent();
}

void RemainElectricCannonBeamHerald::loadParams_() {
    getStaticParam(&mHeraldTime_s, "HeraldTime");
    getDynamicParam(&mWillBeProtected_d, "WillBeProtected");
}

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

// NON_MATCHING: Clang pairs different position and unit scale stores for LockOn and swaps
// the registers holding the callback node and the list during insertion.
void RemainElectricCannonBeamHerald::LockOnEffects::start(ksys::act::Actor* actor) {
    const auto pos = getLockOnPosition();
    mLockOnHandle = ksys::eft::searchAndEmitELink(actor, "LockOn");
    setEffectParams(mLockOnHandle, pos, 1.0f);

    if (mIsNotProtected) {
        mSignHandle = ksys::eft::searchAndEmitELink(actor, "LockOnSign");
        setEffectParams(mSignHandle, pos, 1.0f);
        ksys::xlink::xlinkSearchAndEmit(actor, "LockOnCore", ksys::xlink::SearchType::Both,
                                        &mCoreEffects);
        setEffectParams(mCoreEffects, pos, 1.0f);
    } else {
        ksys::xlink::xlinkSearchAndEmit(actor, "LockOnCore_InBarrier",
                                        ksys::xlink::SearchType::Both, &mBarrierEffects);
        setEffectParams(mBarrierEffects, pos, 1.0f);
    }

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(actor))
        enemy->appendFrameEndCallback(&mListNode);
}

void RemainElectricCannonBeamHerald::LockOnEffects::fade(ksys::act::Actor* actor) {
    fadeELink(mLockOnHandle);
    mCoreEffects.fadeXLink();
    mBarrierEffects.fadeXLink();
    fadeELink(mSignHandle);

    if (sead::DynamicCast<uking::act::Enemy>(actor))
        mListNode.erase();
}

// NON_MATCHING: Clang groups the first LockOn position and scale stores differently and
// hoists the sign handle validity test shared by both protection states before the branch.
void RemainElectricCannonBeamHerald::LockOnEffects::update(ksys::act::Actor* actor) {
    const auto pos = getLockOnPosition();
    setEffectParams(mLockOnHandle, pos, 1.0f);

    if (mIsNotProtected) {
        if (!isHandleValid(mSignHandle))
            mSignHandle = ksys::eft::searchAndEmitELink(actor, "LockOnSign");
        if (!mCoreEffects.isValid()) {
            ksys::xlink::xlinkSearchAndEmit(actor, "LockOnCore", ksys::xlink::SearchType::Both,
                                            &mCoreEffects);
            mBarrierEffects.fadeXLink();
        }
    } else {
        const bool fading =
            isHandleValid(mSignHandle) && mSignHandle.getEvent()->getBitFlag().isOnBit(4);
        if (!fading)
            fadeELink(mSignHandle);
        if (!mBarrierEffects.isValid()) {
            ksys::xlink::xlinkSearchAndEmit(actor, "LockOnCore_InBarrier",
                                            ksys::xlink::SearchType::Both, &mBarrierEffects);
            mCoreEffects.fadeXLink();
        }
    }

    setEffectParams(mSignHandle, pos, 1.0f);
    setEffectParams(mCoreEffects, pos, mScale);
    setEffectParams(mBarrierEffects, pos, mScale);
}

}  // namespace uking::action
