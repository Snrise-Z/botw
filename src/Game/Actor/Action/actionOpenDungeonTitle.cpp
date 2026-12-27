#include "Game/Actor/Action/actionOpenDungeonTitle.h"

#include <prim/seadSafeString.h>

#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/System/UI/UI.h"

namespace uking::action {

OpenDungeonTitle::OpenDungeonTitle(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OpenDungeonTitle::~OpenDungeonTitle() = default;

bool OpenDungeonTitle::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OpenDungeonTitle::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* ui = ksys::ui::UI::instance();
    if (!ui) {
        setFailed();
        return;
    }

    sead::FixedSafeString<256> map_name(StageInfo::getCurrentMapName());
    sead::FixedSafeString<256> sub_map_name(StageInfo::getCurrentMapName());
    ui->openMessage(mMstxt_s, map_name, mSubMstxt_d, sub_map_name, 1);
}

void OpenDungeonTitle::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenDungeonTitle::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
}

void OpenDungeonTitle::calc_() {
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
