#include "KingSystem/Effect/Actor/Action/actionEmitEffectLoopAction.h"

#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2Resource.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/Effect/eftSystem.h"

namespace ksys::eft {

EmitEffectLoopAction::EmitEffectLoopAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EmitEffectLoopAction::~EmitEffectLoopAction() = default;

bool EmitEffectLoopAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EmitEffectLoopAction::enter_(ksys::act::ai::InlineParamPack* params) {
    emitLoopEffect();
}

void EmitEffectLoopAction::leave_() {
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

void EmitEffectLoopAction::loadParams_() {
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
    getDynamicParam(&mOverWrite_d, "OverWrite");
    getDynamicParam(&mNoFade_d, "NoFade");
    getDynamicParam(&mActor_d, "Actor");
    getDynamicParam(&mInstanceName_d, "InstanceName");
    getDynamicParam(&mELinkKey_d, "ELinkKey");
    getDynamicParam(&mOption_d, "Option");
    getDynamicParam(&mCutChangeReset_d, "CutChangeReset");
}

// NON_MATCHING: the resource/createId copies in the handle assignments are emitted in a different
// order and the frame/register allocation differs (a different stack frame size and addressing
// modes are used); the logic is identical.
void EmitEffectLoopAction::calc_() {
    if (!*mCutChangeReset_d)
        return;

    if (System::instance()->mEventKillDelay != 2)
        return;

    mPrevELinkHandle.setResource(mELinkHandle.getEvent());
    mPrevELinkHandle.setCreateId(mELinkHandle.getCreateId());
    emitLoopEffect();

    if (System::instance()->mEventKillDelay != 2)
        return;

    auto* event = mPrevELinkHandle.getEvent();
    if (event && event->getCreateId() == u32(mPrevELinkHandle.getCreateId())) {
        auto* user_instance = event->getUserInstance();
        auto* asset_call_table = event->getAssetCallTable();
        user_instance->checkAndErrorCallInCalc(
            "HandleELink::kill(%s)", xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        asset_call_table = mPrevELinkHandle.getEvent()->getAssetCallTable();
        user_instance->printLogFadeOrKill(mPrevELinkHandle.getEvent(), "HandleELink::kill(%s)",
                                          xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        mPrevELinkHandle.getEvent()->kill();
    }

    mPrevELinkHandle.reset();
}

}  // namespace ksys::eft
