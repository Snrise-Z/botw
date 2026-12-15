#include "Game/Actor/Action/actionDemoVoiceTrigger.h"

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/UI/UI.h"
#include "aal/Arbiter.h"
#include "aal/SystemAccessor.h"

namespace uking::action {

DemoVoiceTrigger::DemoVoiceTrigger(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoVoiceTrigger::~DemoVoiceTrigger() {
    if (mVoiceEmitter) {
        auto* arbiter = aal::SystemAccessor::getArbiter();
        if (arbiter) {
            arbiter->freeEmitter(mVoiceEmitter);
            mVoiceEmitter = nullptr;
        }
    }
}

bool DemoVoiceTrigger::init_(sead::Heap* heap) {
    allocVoiceEmitter(heap);
    return true;
}

void DemoVoiceTrigger::allocVoiceEmitter(sead::Heap* heap) {
    mVoiceEmitter = aal::SystemAccessor::getArbiter()->allocEmitter(heap, "demoVoiceTrigger");
    mPageBreak = false;
}

// NON_MATCHING: only register allocation and stack frame layout differ; the compiler keeps the
// caption flag in a different argument register and arranges the local strings differently.
void DemoVoiceTrigger::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::SafeString label;
    if (getDynamicParam(&label, "Label"))
        mLabel_d = label;

    sead::SafeString actor_instance;
    if (getDynamicParam(&actor_instance, "ActorInstance"))
        mActorInstance_d = actor_instance;

    bool* is_hide_caption = nullptr;
    if (getDynamicParam(&is_hide_caption, "IsHideCaption"))
        mIsHideCaption_d = is_hide_caption;

    playVoiceAndOpenMessage(mLabel_d, *mIsHideCaption_d);
}

void DemoVoiceTrigger::loadParams_() {
    getDynamicParam(&mIsHideCaption_d, "IsHideCaption");
    getDynamicParam(&mLabel_d, "Label");
    getDynamicParam(&mActorInstance_d, "ActorInstance");
}

void DemoVoiceTrigger::calc_() {
    if (mPageBreak) {
        if (!mIsHideCaption)
            ksys::ui::UI::instance()->closeMessageIfOpen();
        mPageBreak = false;
    }

    if (mIsHideCaption)
        return;

    if (!mIsFlowchartEvent)
        return;

    if (mVoiceHandle.isEnabled())
        return;

    if (!ksys::ui::UI::instance()->isMessageOpen())
        return;

    ksys::ui::UI::instance()->closeMessage();
}

void DemoVoiceTrigger::leave_() {
    if (!mIsHideCaption)
        ksys::ui::UI::instance()->closeMessage();
}

}  // namespace uking::action
