#include "Game/Actor/Action/actionEventOpenMessageTips.h"

#include "Game/Actor/Action/actionEventOpenMessageTipsData.h"
#include "KingSystem/System/UI/UI.h"

namespace uking::action {

static MessageTipsGuideData sMessageTipsGuideData;

EventOpenMessageTips::EventOpenMessageTips(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventOpenMessageTips::~EventOpenMessageTips() = default;

bool EventOpenMessageTips::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventOpenMessageTips::enter_(ksys::act::ai::InlineParamPack* params) {
    mTipsShown = false;
    mTipsWaitingForClose = false;

    if (auto* ui = ksys::ui::UI::instance())
        ui->closeMessageDialog();
}

void EventOpenMessageTips::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventOpenMessageTips::loadParams_() {
    getDynamicParam(&mTipsType_d, "TipsType");
    getDynamicParam(&mMessageId_d, "MessageId");
}

// NON_MATCHING: only instruction scheduling and register allocation differ; the compiler keeps
// the string terminator in an extra register and canonicalises some integer comparisons. The
// control flow and side effects are identical.
void EventOpenMessageTips::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* ui = ksys::ui::UI::instance();
    if (!ui) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    if (mTipsWaitingForClose) {
        if (ui->isMessageTipsOpen())
            return;
        setFinished();
        mFlags.set(Flag::Changeable);
        return;
    }

    if (mTipsShown) {
        if (!ui->isMessageTipsOpen())
            return;
        mTipsWaitingForClose = true;
        return;
    }

    if (ui->isMessageTipsOpen()) {
        ksys::ui::closeMessageTipsScreen();
        return;
    }

    const s32 separator = mMessageId_d.rfindIndex(sead::SafeString(":"));
    if (separator < 1) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    const s32 type = *mTipsType_d;
    if (type < 0 || type >= sMessageTipsGuideData.mGuides.size()) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    if (sMessageTipsGuideData.mGuides[type].guide_type == -1) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    sead::FixedSafeString<64> message_set;
    message_set.copy(mMessageId_d, separator);
    const sead::SafeString label(mMessageId_d.cstr() + separator + 1);
    ui->openMessageTips(message_set, label, sMessageTipsGuideData.mGuides[type].guide_type);
    mTipsShown = true;
}

}  // namespace uking::action
