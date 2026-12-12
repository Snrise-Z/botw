#include "Game/Actor/AI/behaviorOnStateXLinkCreate.h"

#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

OnStateXLinkCreate::OnStateXLinkCreate(const InitArg& arg) : Behavior(arg) {}

// NON_MATCHING: clang's dead store elimination removes the virtual table pointer store that the
// original emits at the start of this otherwise empty destructor; nothing else differs (codegen
// difference only).
OnStateXLinkCreate::~OnStateXLinkCreate() = default;

bool OnStateXLinkCreate::init_([[maybe_unused]] sead::Heap* heap) {
    return true;
}

void OnStateXLinkCreate::enter() {
    if (shouldEmitXLink() && !mKey.isEmpty())
        ksys::xlink::xlinkSearchAndEmit(mActor, mKey.cstr(), ksys::xlink::SearchType::Both,
                                        &mEffect);
}

void OnStateXLinkCreate::calc() {}

void OnStateXLinkCreate::leave() {
    killXLinkHandlesAndEmit();
}

void OnStateXLinkCreate::killXLinkHandlesAndEmit() {
    if (*mIsEndKill) {
        {
            xlink2::HandleELink& handle = mEffect.mELink;
            auto* event = handle.getEvent();
            if (event != nullptr && event->getCreateId() == u32(handle.getCreateId())) {
                auto* user = event->getUserInstance();
                user->checkAndErrorCallInCalc(
                    "HandleELink::kill(%s)",
                    xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
                user->printLogFadeOrKill(
                    handle.getEvent(), "HandleELink::kill(%s)",
                    xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
                handle.getEvent()->kill();
            }
        }
        {
            xlink2::HandleSLink& handle = mEffect.mSLink;
            auto* event = handle.getEvent();
            if (event != nullptr && event->getCreateId() == u32(handle.getCreateId())) {
                auto* user = event->getUserInstance();
                user->checkAndErrorCallInCalc(
                    "HandleSLink::fade(%s)",
                    xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
                user->printLogFadeOrKill(
                    handle.getEvent(), "HandleSLink::fade(%s)",
                    xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
                handle.getEvent()->fade(-1);
            }
        }
    } else if (*mIsEndFade) {
        mEffect.fadeXLink();
    }

    if (!mEndKey.isEmpty())
        ksys::xlink::xlinkSearchAndEmit(mActor, mEndKey.cstr(), ksys::xlink::SearchType::Both,
                                        nullptr);
}

void OnStateXLinkCreate::loadParams() {
    getBool(&mIsEndKill, "IsEndKill");
    getBool(&mIsEndFade, "IsEndFade");
    getString(&mKey, "Key");
    getString(&mEndKey, "EndKey");
}

bool OnStateXLinkCreate::shouldEmitXLink() {
    return true;
}

}  // namespace uking::behavior
