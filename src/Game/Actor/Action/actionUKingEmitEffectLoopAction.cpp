#include "Game/Actor/Action/actionUKingEmitEffectLoopAction.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2Resource.h>
#include <xlink2/xlink2UserInstanceELink.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

namespace {

/// xlink2::EventELink::mDelayEmitParam is private and directly follows the Event base, so
/// compute its address instead of accessing the member directly.
xlink2::EventELink::DelayEmitParam* getDelayEmitParam(xlink2::Event* event) {
    return reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(reinterpret_cast<u8*>(event) +
                                                                 sizeof(xlink2::Event));
}

}  // namespace

UKingEmitEffectLoopAction::UKingEmitEffectLoopAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

UKingEmitEffectLoopAction::~UKingEmitEffectLoopAction() = default;

bool UKingEmitEffectLoopAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void UKingEmitEffectLoopAction::enter_(ksys::act::ai::InlineParamPack* params) {
    emitLoopEffectOnEventActor();
}

void UKingEmitEffectLoopAction::leave_() {
    if (*mNoFade_d)
        return;

    auto* event = mELinkHandle.getEvent();
    if (!event)
        return;

    if (event->getCreateId() != u32(mELinkHandle.getCreateId()))
        return;

    auto* user_instance = event->getUserInstance();
    auto* asset_call_table = event->getAssetCallTable();
    user_instance->checkAndErrorCallInCalc("HandleELink::fade(%s)",
                                           xlink2::solveOffset<char>(asset_call_table->keyNamePos));

    asset_call_table = mELinkHandle.getEvent()->getAssetCallTable();
    user_instance->printLogFadeOrKill(mELinkHandle.getEvent(), "HandleELink::fade(%s)",
                                      xlink2::solveOffset<char>(asset_call_table->keyNamePos));

    mELinkHandle.getEvent()->fade(-1);
}

void UKingEmitEffectLoopAction::calc_() {
    if (!*mCutChangeReset_d)
        return;

    if (ksys::eft::System::instance()->mEventKillDelay != 2)
        return;

    auto* event = mELinkHandle.getEvent();
    if (event && event->getCreateId() == u32(mELinkHandle.getCreateId())) {
        auto* user_instance = event->getUserInstance();
        auto* asset_call_table = event->getAssetCallTable();
        user_instance->checkAndErrorCallInCalc(
            "HandleELink::kill(%s)", xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        asset_call_table = mELinkHandle.getEvent()->getAssetCallTable();
        user_instance->printLogFadeOrKill(mELinkHandle.getEvent(), "HandleELink::kill(%s)",
                                          xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        mELinkHandle.getEvent()->kill();
    }

    mELinkHandle.reset();
    emitLoopEffectOnEventActor();
}

// NON_MATCHING: the Euler-angle rotation matrix is built with a different floating point register
// assignment and instruction schedule (clang keeps a different set of intermediate sine/cosine
// products live); the values written and the control flow are identical.
void UKingEmitEffectLoopAction::emitLoopEffectOnEventActor() {
    if (!mOption_d.isEmpty()) {
        const bool clearWind = ksys::gdt::getBoolByKey("Clear_RemainsWind", false);
        const bool clearWater = ksys::gdt::getBoolByKey("Clear_RemainsWater", false);
        const bool clearElectric = ksys::gdt::getBoolByKey("Clear_RemainsElectric", false);
        const bool clearFire = ksys::gdt::getBoolByKey("Clear_RemainsFire", false);

        s32 numClear = 0;
        if (clearWind)
            ++numClear;
        if (clearWater)
            ++numClear;
        if (clearElectric)
            ++numClear;
        if (clearFire)
            ++numClear;

        if (mOption_d == "Beam_Wind" && !clearWind)
            return;
        if (mOption_d == "Beam_Water" && !clearWater)
            return;
        if (mOption_d == "Beam_Elect" && !clearElectric)
            return;
        if (mOption_d == "Beam_Fire" && !clearFire)
            return;

        if (mOption_d == "Beam_1" && numClear != 1)
            return;
        if (mOption_d == "Beam_2" && numClear != 2)
            return;
        if (mOption_d == "Beam_3" && numClear != 3)
            return;
        if (mOption_d == "Beam_4" && numClear != 4)
            return;
    }

    auto* manager = ksys::evt::Manager::instance();
    auto* link = manager->getBaseProcLinkFromActiveEvent(mActor_d.cstr(), mInstanceName_d.cstr());
    if (!link) {
        if (mActor_d != "GameROMPlayer")
            return;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::evt::Manager::instance()->getPlayerLink()->getActorViaAccessor(&accessor);
        auto* effects = accessor.getXLink();
        if (effects && effects->mELinkUserInstance) {
            auto* elink = static_cast<xlink2::UserInstanceELink*>(effects->mELinkUserInstance);
            mELinkHandle = elink->searchAndEmit(mELinkKey_d.cstr());
        }
    } else {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        if (accessor.getXLink()) {
            auto* effects = accessor.getXLink();
            if (effects && effects->mELinkUserInstance) {
                auto* elink = static_cast<xlink2::UserInstanceELink*>(effects->mELinkUserInstance);
                mELinkHandle = elink->searchAndEmit(mELinkKey_d.cstr());

                if (mELinkHandle.getEvent() == nullptr ||
                    mELinkHandle.getEvent()->getCreateId() != u32(mELinkHandle.getCreateId())) {
                    sead::FormatFixedSafeString<128> msg(
                        "EFF_ERR[EmitEffectLoopAction::enter_][%s]", mELinkKey_d.cstr());
                }
            }
        }

        if (*mOverWrite_d) {
            sead::Vector3f scale_vec(*mScale_d, *mScale_d, *mScale_d);
            sead::Vector3f rot_vec(*mX_d, *mY_d, *mZ_d);
            sead::Vector3f trans_vec(*mRX_d, *mRY_d, *mRZ_d);
            sead::Matrix34f mtx;
            mtx.makeSRT(scale_vec, rot_vec, trans_vec);

            auto* event = mELinkHandle.getEvent();
            if (event && event->getCreateId() == u32(mELinkHandle.getCreateId())) {
                auto* param = getDelayEmitParam(event);
                param->matrix34f = mtx;
                param->scale.set(1.0f, 1.0f, 1.0f);
                param->flag1.setBit(3);
            }

            event = mELinkHandle.getEvent();
            if (event && event->getCreateId() == u32(mELinkHandle.getCreateId())) {
                auto* param = getDelayEmitParam(event);
                param->color = sead::Color4f(*mR_d, *mG_d, *mB_d, *mA_d);
                param->flag1.setBit(0);
            }
        }
    }
}

void UKingEmitEffectLoopAction::loadParams_() {
    getDynamicParam(&mScale_d, "Scale");
    getDynamicParam(&mX_d, "X");
    getDynamicParam(&mY_d, "Y");
    getDynamicParam(&mZ_d, "Z");
    getDynamicParam(&mRX_d, "RX");
    getDynamicParam(&mRY_d, "RY");
    getDynamicParam(&mRZ_d, "RZ");
    getDynamicParam(&mR_d, "R");
    getDynamicParam(&mG_d, "G");
    getDynamicParam(&mB_d, "B");
    getDynamicParam(&mA_d, "A");
    getDynamicParam(&mNoFade_d, "NoFade");
    getDynamicParam(&mOverWrite_d, "OverWrite");
    getDynamicParam(&mCutChangeReset_d, "CutChangeReset");
    getDynamicParam(&mActor_d, "Actor");
    getDynamicParam(&mInstanceName_d, "InstanceName");
    getDynamicParam(&mELinkKey_d, "ELinkKey");
    getDynamicParam(&mOption_d, "Option");
}

}  // namespace uking::action
