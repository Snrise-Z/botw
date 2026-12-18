#include "Game/Actor/Action/actionOpenDungeonSmallTitle.h"

#include <prim/seadSafeString.h>

#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/System/UI/UI.h"

namespace uking::action {

OpenDungeonSmallTitle::OpenDungeonSmallTitle(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OpenDungeonSmallTitle::~OpenDungeonSmallTitle() = default;

bool OpenDungeonSmallTitle::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenDungeonSmallTitle::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* ui = ksys::ui::UI::instance();
    if (!ui) {
        setFailed();
        return;
    }

    sead::FixedSafeString<256> map_name(uking::StageInfo::getCurrentMapName());
    sead::FixedSafeString<256> map_name2(uking::StageInfo::getCurrentMapName());
    ui->openMessageDialog(mMstxt_s, map_name, mSubMstxt_d, map_name2);
}

void OpenDungeonSmallTitle::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenDungeonSmallTitle::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
}

void OpenDungeonSmallTitle::calc_() {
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
