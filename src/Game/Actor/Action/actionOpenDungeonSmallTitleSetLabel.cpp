#include "Game/Actor/Action/actionOpenDungeonSmallTitleSetLabel.h"

#include <prim/seadSafeString.h>

#include "KingSystem/System/UI/UI.h"

namespace uking::action {

OpenDungeonSmallTitleSetLabel::OpenDungeonSmallTitleSetLabel(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

OpenDungeonSmallTitleSetLabel::~OpenDungeonSmallTitleSetLabel() = default;

bool OpenDungeonSmallTitleSetLabel::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenDungeonSmallTitleSetLabel::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* ui = ksys::ui::UI::instance();
    if (!ui || mLabelName_d.isEmpty()) {
        setFailed();
        return;
    }

    sead::FixedSafeString<256> label(mLabelName_d);
    sead::FixedSafeString<256> sub_label(mLabelName_d);
    ui->openMessageDialog(mMstxt_s, label, mSubMstxt_d, sub_label);
}

void OpenDungeonSmallTitleSetLabel::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenDungeonSmallTitleSetLabel::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
    getDynamicParam(&mLabelName_d, "LabelName");
}

void OpenDungeonSmallTitleSetLabel::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* ui = ksys::ui::UI::instance();
    if (!ui) {
        setFailed();
        return;
    }

    if (ui->isMessageDialogClosed())
        setFinished();
}

}  // namespace uking::action
