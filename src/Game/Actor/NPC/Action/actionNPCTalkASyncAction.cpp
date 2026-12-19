#include "Game/Actor/NPC/Action/actionNPCTalkASyncAction.h"

#include <prim/seadSafeString.h>

#include "KingSystem/System/UI/UI.h"

namespace uking::action {

NPCTalkASyncAction::NPCTalkASyncAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCTalkASyncAction::~NPCTalkASyncAction() = default;

bool NPCTalkASyncAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: pure codegen difference. The bounds check that rejects a negative label index is
// provably redundant here (separator_idx >= 1), so clang folds it away and the original's
// conditional compare becomes a single comparison; independent instructions are also scheduled
// differently. Calls, conditions and stored values are identical. sead's getPart() is spelled out
// because this revision returns cEmptyString (a memory load) where the original uses a direct
// empty string.
bool NPCTalkASyncAction::oneShot_() {
    auto* ui = ksys::ui::UI::instance();
    if (!ui)
        return true;

    // The message id has the form "<message set>:<label>".
    const s32 separator_idx = mMessageId_d.rfindIndex(":");
    if (separator_idx >= 1) {
        sead::FixedSafeString<256> message_set;
        message_set.copy(mMessageId_d, separator_idx);
        ui->closeBalloonForActor(mActor, false);
        const s32 label_idx = separator_idx + 1;
        const sead::SafeString label =
            label_idx < 0 || label_idx > mMessageId_d.calcLength() ?
                sead::SafeString() :
                sead::SafeString(mMessageId_d.getStringTop() + label_idx);
        ui->openBalloon(message_set, label, mActor, *mDispFrame_d, *mIsChecked_d);
    }

    return true;
}

void NPCTalkASyncAction::loadParams_() {
    getDynamicParam(&mDispFrame_d, "DispFrame");
    getDynamicParam(&mIsChecked_d, "IsChecked");
    getDynamicParam(&mMessageId_d, "MessageId");
}

}  // namespace uking::action
