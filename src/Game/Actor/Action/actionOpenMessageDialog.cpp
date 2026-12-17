#include "Game/Actor/Action/actionOpenMessageDialog.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

OpenMessageDialog::OpenMessageDialog(const InitArg& arg) : OpenMessageDialogBase(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
OpenMessageDialog::~OpenMessageDialog() {
    mASName_d.~SafeStringBase();
}

bool OpenMessageDialog::init_(sead::Heap* heap) {
    return OpenMessageDialogBase::init_(heap);
}

void OpenMessageDialog::enter_(ksys::act::ai::InlineParamPack* params) {
    OpenMessageDialogBase::enter_(params);
}

void OpenMessageDialog::leave_() {
    OpenMessageDialogBase::leave_();
}

void OpenMessageDialog::loadParams_() {
    OpenMessageDialogBase::loadParams_();
    getDynamicParam(&mASName_d, "ASName");
}

void OpenMessageDialog::calc_() {
    OpenMessageDialogBase::calc_();
}

const char* OpenMessageDialog::getASName() {
    return mASName_d.cstr();
}

void OpenMessageDialog::playTalkAS(const sead::SafeString& name) {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    as_list->playAS(name, -1.0f);
}

}  // namespace uking::action
