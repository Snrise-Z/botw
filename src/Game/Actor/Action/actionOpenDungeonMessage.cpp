#include "Game/Actor/Action/actionOpenDungeonMessage.h"

#include <prim/seadSafeString.h>

#include "KingSystem/System/UI/UI.h"

namespace uking::action {

OpenDungeonMessage::OpenDungeonMessage(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OpenDungeonMessage::~OpenDungeonMessage() = default;

bool OpenDungeonMessage::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the signed lower bound is canonicalised as "<= 0" instead of "< 1". Codegen only.
void OpenDungeonMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* ui = ksys::ui::UI::instance();
    if (!ui) {
        setFailed();
        return;
    }

    // The message id has the form "<message set>:<label>".
    const s32 idx = mMessageId_d.rfindIndex(":");
    if (idx < 1) {
        setFailed();
        return;
    }

    sead::FixedSafeString<256> message_set;
    message_set.copy(mMessageId_d, idx);
    const sead::SafeString label(mMessageId_d.cstr() + (idx + 1));
    ui->openMessage(message_set, label);
}

void OpenDungeonMessage::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenDungeonMessage::loadParams_() {
    getDynamicParam(&mMessageId_d, "MessageId");
}

void OpenDungeonMessage::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* ui = ksys::ui::UI::instance();
    if (!ui) {
        setFailed();
        return;
    }

    if (ui->isMessageClosed())
        setFinished();
}

}  // namespace uking::action
