#include "Game/Actor/Action/actionOpenDungeonTitleSetLabel.h"

#include <prim/seadSafeString.h>

#include "KingSystem/System/UI/UI.h"

namespace uking::action {

OpenDungeonTitleSetLabel::OpenDungeonTitleSetLabel(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

OpenDungeonTitleSetLabel::~OpenDungeonTitleSetLabel() = default;

bool OpenDungeonTitleSetLabel::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenDungeonTitleSetLabel::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* ui = ksys::ui::UI::instance();
    if (!ui || mLabelName_d.isEmpty()) {
        setFailed();
        return;
    }

    sead::FixedSafeString<256> label(mLabelName_d);
    sead::FixedSafeString<256> sub_label(mLabelName_d);
    ui->openMessage(mMstxt_s, label, mSubMstxt_d, sub_label, 1);
}

void OpenDungeonTitleSetLabel::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenDungeonTitleSetLabel::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
    getDynamicParam(&mLabelName_d, "LabelName");
}

void OpenDungeonTitleSetLabel::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* ui = ksys::ui::UI::instance();
    if (!ui) {
        setFailed();
        return;
    }

    if (ui->isDungeonTitleClosed())
        setFinished();
}

}  // namespace uking::action
