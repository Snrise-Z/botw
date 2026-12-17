#include "Game/Actor/Action/actionOpenEnduranceFloorNumber.h"

#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/UI/UI.h"

namespace uking::action {

OpenEnduranceFloorNumber::OpenEnduranceFloorNumber(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

OpenEnduranceFloorNumber::~OpenEnduranceFloorNumber() = default;

bool OpenEnduranceFloorNumber::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the temporary FixedSafeString buffer initialisation is dropped as a dead store
// here, and some temporaries are allocated to different registers; the checks, the calls and the
// resulting strings are identical.
void OpenEnduranceFloorNumber::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* ui = ksys::ui::UI::instance();
    if (!ui) {
        setFailed();
        return;
    }

    if (mLabelName_d.isEmpty()) {
        setFailed();
        return;
    }

    auto* mgr = ksys::gdt::Manager::instance();
    if (!mgr) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    s32 floor_num = 0;
    mgr->getParamBypassPerm().get().getS32(&floor_num, mGameDataIntFloorNum_d);

    sead::FixedSafeString<256> label(mLabelName_d);
    sead::FixedSafeString<256> label_with_floor;
    label_with_floor.format("%s%d", mLabelName_d.cstr(), floor_num);

    ui->openMessageDialog(mMstxt_s, label, mSubMstxt_d, label_with_floor);
}

void OpenEnduranceFloorNumber::leave_() {
    ksys::act::ai::Action::leave_();
}

void OpenEnduranceFloorNumber::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
    getDynamicParam(&mLabelName_d, "LabelName");
    getDynamicParam(&mGameDataIntFloorNum_d, "GameDataIntFloorNum");
}

void OpenEnduranceFloorNumber::calc_() {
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
